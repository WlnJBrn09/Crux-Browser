#!/usr/bin/env vpython3
# pylint: disable=line-too-long
"""This script runs `npm audit' and `cargo audit' on relevant paths in the
repo."""

# Copyright (c) 2020 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

import argparse
import hashlib
import json
import os
import subprocess
import shutil
import sys
import urllib.error
import urllib.parse
import urllib.request

REQUEST_TIMEOUT_S = 30
IGNORED_CARGO_ADVISORIES = []
IGNORED_NPM_ADVISORIES = []


def get_remote_audit_config(
    url="https://raw.githubusercontent.com/brave/audit-config/main/config.json",
    expected_sha256=None,
    timeout=REQUEST_TIMEOUT_S,
):
    scheme = urllib.parse.urlsplit(url).scheme
    if scheme != 'https':
        raise ValueError(f'Audit config URL must use https: {url!r}')
    with urllib.request.urlopen(url, timeout=timeout) as response:
        payload = response.read()
    if expected_sha256 is not None:
        actual = hashlib.sha256(payload).hexdigest()
        if actual.lower() != expected_sha256.lower():
            raise ValueError(
                f'Audit config SHA-256 mismatch: expected {expected_sha256}, '
                f'got {actual}'
            )
    return json.loads(payload.decode("utf-8"))


def load_audit_config(args):
    """Populate ignored advisory lists from a local file or pinned remote URL."""
    audit_config = None
    if args.audit_config:
        with open(args.audit_config, 'r', encoding='utf-8') as f:
            audit_config = json.load(f)
    elif args.remote_audit_config_url:
        if not args.audit_config_sha256:
            raise ValueError(
                '--audit_config_sha256 is required when fetching '
                '--remote_audit_config_url'
            )
        audit_config = get_remote_audit_config(
            url=args.remote_audit_config_url,
            expected_sha256=args.audit_config_sha256,
        )
    if not audit_config:
        return [], []
    ignore = audit_config.get("ignore", {})
    cargo = [e["advisory"] for e in ignore.get("cargo", []) if "advisory" in e]
    npm = [e["advisory"] for e in ignore.get("npm", []) if "advisory" in e]
    return cargo, npm

# Use all (sub)paths except these for npm audit.
NPM_EXCLUDE_PATHS = [
    'build',
    os.path.join('node_modules'),
    os.path.join('tools', 'crates'),
]

# Only check Cargo.lock for these paths.
CARGO_INCLUDE_PATHS = [
    os.path.join('third_party', 'rust', 'chromium_crates_io'),
    os.path.join('tools', 'crates'),
    os.path.join('tools', 'crux_tools'),
    os.path.join('tools', 'crux_py'),
    os.path.join('components', 'skus', 'browser', 'rs', 'wasm'),
]


def main():
    """Audit a specified path, or the whole project."""

    args = parse_args()
    try:
        ignored_cargo, ignored_npm = load_audit_config(args)
    except (urllib.error.URLError, TimeoutError, OSError, ValueError) as exc:
        print(f'Failed to load audit config: {exc}', file=sys.stderr)
        return 1
    IGNORED_CARGO_ADVISORIES[:] = ignored_cargo
    IGNORED_NPM_ADVISORIES[:] = ignored_npm

    if len(IGNORED_NPM_ADVISORIES) > 0:
        print(
            f"Ignoring NPM advisories "
            f"{', '.join(map(str, IGNORED_NPM_ADVISORIES))}"
        )
    if len(IGNORED_CARGO_ADVISORIES) > 0:
        print(
            f"Ignoring Cargo advisories "
            f"{', '.join(map(str, IGNORED_CARGO_ADVISORIES))}"
        )

    args.source_root = os.path.abspath(args.source_root)
    errors = 0

    if args.input_dir:
        return audit_path(os.path.abspath(args.input_dir), args)

    for path in [
        os.path.dirname(os.path.dirname(args.source_root)),
        args.source_root,
    ]:
        errors += audit_path(path, args)

    for dir_path, dirs, _ in os.walk(args.source_root):
        for dir_name in dirs:
            full_path = os.path.join(dir_path, dir_name)
            errors += audit_path(full_path, args)

    for p in CARGO_INCLUDE_PATHS:
        print(f'Auditing (cargo) {p}')
        errors += cargo_audit_deps(os.path.join(args.source_root, p), args)

    if args.output:
        with open(args.output, 'w', encoding='utf-8') as f:
            json.dump(errors, f)

    return errors > 0


def audit_path(path, args):
    """Audit the specified path (relative, or absolute)."""
    errors = 0

    full_path = os.path.join(os.path.abspath(path), "")
    if (
        os.path.isfile(os.path.join(path, 'package.json'))
        and os.path.isfile(os.path.join(path, 'package-lock.json'))
        and not any(
            full_path.startswith(os.path.join(args.source_root, p, ""))
            for p in NPM_EXCLUDE_PATHS
        )
    ):
        print(f'Auditing (npm) {path}')
        errors += npm_audit_deps(path, args)

    if (
        os.path.isfile(os.path.join(path, 'package.json'))
        and os.path.isfile(os.path.join(path, 'pnpm-lock.yaml'))
        and not any(
            full_path.startswith(os.path.join(args.source_root, p, ""))
            for p in NPM_EXCLUDE_PATHS
        )
    ):
        print(f'Auditing (pnpm) {path}')
        errors += pnpm_audit_deps(path, args)

    return errors


def npm_audit_deps(path, args):
    """Run `npm audit' in the specified path."""

    npm_cmd = 'npm'
    if sys.platform.startswith('win'):
        npm_cmd = 'npm.cmd'

    npm_args = [npm_cmd, 'audit', '--json']
    if not args.audit_dev_deps:
        # Don't support npm audit --production until dev dependencies are
        # correctly identified in package.json
        print('npm audit --production not supported; auditing dev dependencies')
    with subprocess.Popen(
        npm_args, stdout=subprocess.PIPE, cwd=path
    ) as audit_process:
        output, _ = audit_process.communicate()

    try:
        # results from audit
        result = json.loads(output.decode('UTF-8'))
        # npm7 uses a different format from earlier versions
        assert 'vulnerabilities' in result or 'advisories' in result
    except (ValueError, AssertionError):
        # This can happen in the case of an NPM network error
        print('Audit failed to return valid json')
        return 1

    resolutions = extract_resolutions(result)

    if len(resolutions) > 0:
        print('Result: Audit failed due to vulnerabilities')
        print(json.dumps(resolutions, indent=2))
        return 1

    print('Result: Audit finished, no vulnerabilities found')
    return 0


def pnpm_audit_deps(path, args):
    """Run `pnpm audit' in the specified path."""

    pnpm_path = shutil.which('pnpm')
    if not pnpm_path:
        print('pnpm not found')
        return 1

    pnpm_args = [pnpm_path, 'audit', '--json']
    if not args.audit_dev_deps:
        # Don't support pnpm audit --prod until dev dependencies are
        # correctly identified in package.json
        print('pnpm audit --prod not supported; auditing dev dependencies')
    with subprocess.Popen(
        pnpm_args, stdout=subprocess.PIPE, cwd=path
    ) as audit_process:
        output, _ = audit_process.communicate()

    try:
        # results from audit
        result = json.loads(output.decode('UTF-8'))
        assert 'vulnerabilities' in result or 'advisories' in result
    except (ValueError, AssertionError):
        # This can happen in the case of a network error
        print('Audit failed to return valid json')
        return 1

    resolutions = extract_resolutions(result)

    if len(resolutions) > 0:
        print('Result: Audit failed due to vulnerabilities')
        print(json.dumps(resolutions, indent=2))
        return 1

    print('Result: Audit finished, no vulnerabilities found')
    return 0


def cargo_audit_deps(path, args):
    """Run `cargo audit' in the specified path."""
    cargo_args = []
    cargo_args.append(args.cargo_audit_exe)
    cargo_args.append("audit")
    cargo_args.append("--file")
    cargo_args.append(os.path.join(path, "Cargo.lock"))
    for advisory in IGNORED_CARGO_ADVISORIES:
        cargo_args.append("--ignore")
        cargo_args.append(advisory)

    return subprocess.call(cargo_args)


def extract_resolutions(result):
    """Extract resolutions from advisories present in the result."""

    resolutions = []
    # npm 7+
    if 'vulnerabilities' in result:
        advisories = result['vulnerabilities']
        if len(advisories) == 0:
            return resolutions
        for _, v in advisories.items():
            via = v['via']
            for item in via:
                if (
                    isinstance(item, dict)
                    and item['url'] not in IGNORED_NPM_ADVISORIES
                ):
                    resolutions.append(item['url'])
    # npm 6 and earlier
    if 'advisories' in result:
        advisories = result['advisories']
        if len(advisories) == 0:
            return resolutions
        for _, v in advisories.items():
            url = v['url']
            if url not in IGNORED_NPM_ADVISORIES:
                resolutions.append(url)
    return resolutions


def parse_args():
    """Parse command line arguments."""

    parser = argparse.ArgumentParser(description='Audit crux-core npm deps')
    parser.add_argument('input_dir', nargs='?', help='Directory to check')
    parser.add_argument(
        '--source_root',
        required=True,
        help='Full path of the src/crux directory',
    )
    parser.add_argument('--cargo_audit_exe', required=True)
    parser.add_argument(
        '--audit_dev_deps', action='store_true', help='Audit dev dependencies'
    )
    parser.add_argument('--output', help='Output file')
    parser.add_argument(
        '--audit_config',
        help='Path to local JSON file containing ignored advisories',
    )
    parser.add_argument(
        '--remote_audit_config_url',
        help='HTTPS URL of JSON file containing ignored advisories '
        '(requires --audit_config_sha256)',
    )
    parser.add_argument(
        '--audit_config_sha256',
        help='Expected SHA-256 hex digest for --remote_audit_config_url',
    )
    return parser.parse_args()


if __name__ == '__main__':
    sys.exit(main())

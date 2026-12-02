#!/usr/bin/env python3
# Copyright (c) 2025 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""
Helper script for GN to run an arbitrary binary with environment variables from
a response file.

Run with:
  python3 gn_run_rsp.py <file.rsp>

Example response file:
  PATH=./ wasm-pack build
"""

import os
import shutil
import subprocess
import shlex
import sys


# Paths prefixed with abs@ will be converted to absolute paths.
def maybe_abspath(value):
    entries = value.split(os.pathsep)
    for index, entry in enumerate(entries):
        prefix, marker, path = entry.partition('abs@')
        if marker:
            entries[index] = prefix + os.path.abspath(path)

    return os.pathsep.join(entries)


def main():
    if len(sys.argv) < 2:
        print('Usage: python3 gn_run_rsp.py <file.rsp>', file=sys.stderr)
        sys.exit(1)

    response_file = sys.argv[1]
    try:
        with open(response_file, 'r', encoding='utf-8') as f:
            content = f.read()
    except IOError as e:
        print(
            f'Error reading response file {response_file}: {e}', file=sys.stderr
        )
        sys.exit(1)

    args = shlex.split(content)

    # Resolve any abs@ paths
    for index, arg in enumerate(args):
        args[index] = maybe_abspath(arg)

    # Parse environment variables from command line arguments.
    env_vars = {}
    for arg in args:
        if '=' in arg:
            name, value = arg.split('=', 1)
            env_vars[name] = value
        else:
            break

    if len(env_vars) >= len(args):
        print(
            f'No command specified in response file {response_file}',
            file=sys.stderr,
        )
        sys.exit(1)

    # Ensure the command contains a path (absolute or relative)
    cmd = args[len(env_vars)]
    if os.path.basename(cmd) == cmd:
        print(f'The command to run must have a path: {cmd}', file=sys.stderr)
        sys.exit(1)

    # The rest of the arguments are passed directly to the executable.
    args = args[len(env_vars) :]

    # Always prepend PATH if set
    orig_path = os.getenv('PATH', '')
    if env_vars.get('PATH') is not None:
        env_vars['PATH'] = env_vars['PATH'] + os.pathsep + orig_path

    env = os.environ.copy()
    env.update(env_vars)

    # On non-Debian Linux distributions (e.g. Arch), Chromium's prebuilt cargo
    # may fail to load libcurl-gnutls.so.4 even though bundled rustc works fine.
    # Fall back to a working host cargo (for direct cargo calls as well as
    # tools like wasm-pack that spawn cargo via $CARGO or $PATH) while
    # preserving bundled RUSTC and --frozen vendored dependencies.
    if sys.platform.startswith('linux'):
        cargo_candidate = None
        if os.path.basename(args[0]) == 'cargo':
            cargo_candidate = args[0]
        elif env.get('CARGO'):
            cargo_candidate = env['CARGO']
        else:
            cargo_candidate = shutil.which('cargo', path=env.get('PATH', ''))

        if cargo_candidate:
            probe = subprocess.run(
                [cargo_candidate, '--version'],
                env=env,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
            )
            if probe.returncode == 127:
                broken_dir = os.path.dirname(os.path.abspath(cargo_candidate))
                search_path = os.pathsep.join(
                    p
                    for p in orig_path.split(os.pathsep)
                    if p and os.path.abspath(p) != broken_dir
                )
                host_cargo = shutil.which('cargo', path=search_path)
                if host_cargo:
                    if os.path.basename(args[0]) == 'cargo':
                        args[0] = host_cargo
                    env['CARGO'] = host_cargo
                    bundled_rustc = os.path.join(broken_dir, 'rustc')
                    if not env.get('RUSTC') and os.path.exists(bundled_rustc):
                        env['RUSTC'] = bundled_rustc
                    # Expose only `cargo` via a shim directory so tools like
                    # wasm-pack that search PATH pick host cargo without
                    # shadowing Chromium's bundled rustc/wasm32 toolchain.
                    shim_dir = os.path.join(
                        os.path.dirname(os.path.abspath(response_file)),
                        '.crux_cargo_shim',
                    )
                    os.makedirs(shim_dir, exist_ok=True)
                    shim_cargo = os.path.join(shim_dir, 'cargo')
                    if not os.path.lexists(shim_cargo):
                        try:
                            os.symlink(host_cargo, shim_cargo)
                        except FileExistsError:
                            pass
                    env['PATH'] = shim_dir + os.pathsep + env.get('PATH', '')

    ret = subprocess.call(args, env=env)
    if ret != 0:
        if ret <= -100:
            # Windows error codes such as 0xC0000005 and 0xC0000409 are much
            # easier to recognize and differentiate in hex. In order to print
            # them as unsigned hex we need to add 4 Gig to them.
            print(
                '%s failed with exit code 0x%08X'
                % (response_file, ret + (1 << 32))
            )
        else:
            print('%s failed with exit code %d' % (response_file, ret))
    sys.exit(ret)


if __name__ == '__main__':
    main()

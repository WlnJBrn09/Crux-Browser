#!/usr/bin/env python3

# Copyright (c) 2024 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

from argparse import ArgumentParser
from urllib.parse import urlsplit
from crux_chromium_utils import wspath
from deps_config import DEPS_PACKAGES_URL

import deps


def build_dep_url(dep_path):
    if not dep_path or dep_path.startswith('/') or '\\' in dep_path:
        raise ValueError(f'Invalid dep_path: {dep_path!r}')
    parsed = urlsplit(dep_path)
    if parsed.scheme or parsed.netloc or parsed.query or parsed.fragment:
        raise ValueError(f'Invalid dep_path: {dep_path!r}')
    parts = dep_path.split('/')
    if any(part in ('', '.', '..') for part in parts):
        raise ValueError(f'Invalid dep_path: {dep_path!r}')
    base = DEPS_PACKAGES_URL.rstrip('/')
    return base + '/' + dep_path


def main():
    args = parse_args()
    dep_url = build_dep_url(args.dep_path)
    dest_dir = wspath(args.dest_dir)
    deps.DownloadIfChanged(
        dep_url, dest_dir, args.path_prefix, sha256=args.sha256
    )


def parse_args():
    parser = ArgumentParser(description='Download and extract an archive.')
    parser.add_argument('dep_path')
    parser.add_argument('dest_dir')
    parser.add_argument('path_prefix', nargs='?', default=None)
    parser.add_argument(
        '--sha256',
        required=True,
        help='Expected SHA-256 hex digest of the downloaded archive.',
    )
    return parser.parse_args()


if __name__ == '__main__':
    main()

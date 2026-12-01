#!/usr/bin/env python3
# Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""Keeps the upstream product name out of the tree.

Crux renamed every path, identifier and string it inherited from its upstream.
The old name may remain only where it names something external:
  - licence notices and the company named in them (MPL forbids removing them),
  - hostnames, emails and URLs of servers and sites run by others,
  - third-party npm/crate names and paths into those packages,
  - header, SKU, app-id and query values that the upstream's live servers
    expect, and Chromium's own identifiers that contain the name.
Vendored crates and LICENSE files are left untouched.

The old name is assembled from pieces below so this file passes its own check.

Usage (from src/crux):
  crux_rename_upstream.py check   list occurrences outside the allowed spans
  crux_rename_upstream.py apply   rename paths and contents (after an upstream
                                  merge; then re-run gn gen and fix GRIT .xtb
                                  ids for any English text that changed)
"""

import os
import re
import subprocess
import sys

OLD = 'b' + 'rave'
NEW = 'crux'
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))

WORD = re.compile(OLD, re.I)

_EXT_HOSTS = (r'github\.com|raw\.githubusercontent\.com|gist\.github\.com|'
              r'codeload\.github\.com|(?:www\.)?npmjs\.(?:com|org)|'
              r'registry\.npmjs\.org|crates\.io|docs\.rs|hackerone\.com|'
              r'twitter\.com|x\.com|reddit\.com|(?:www\.)?youtube\.com|'
              r'ghcr\.io|hub\.docker\.com|[a-z0-9-]+\.googlesource\.com|'
              r'storage\.googleapis\.com|apps\.apple\.com|play\.google\.com|'
              r'chrome\.google\.com|chromewebstore\.google\.com|'
              r'addons\.mozilla\.org|[a-z]+\.wikipedia\.org|'
              r'bugs\.chromium\.org|issues\.chromium\.org|crbug\.com|'
              r'web\.archive\.org')
_URL_TAIL = r'[^\s"\'<>()\[\]`\\]*'
# Upstream GitHub repositories referenced as "<org>/<repo>".
_GH_REPOS = ('@-browser|@-core|@-core-crx-packager|@-variations|@-ui|sta-rs|'
             'adblock-rust|adblock-resources|adblock-lists|blockies|'
             'constellation|go-sync|go-update|@-site-specific-scripts|@-ios|'
             '@-talk|wallet-standard-@|@-browser-builds|@-extension|'
             'qa-resources|devops|security|reviews|@-intl')

_ALLOWED = [
    ('notice', r'(?m)^[^\n]*\bCopyright\b[^\n]*$'),
    ('authors', r'The @@ Authors|@@ Authors'),
    ('company', r'@@ Software(?:,? Inc\.?| International(?: SEZC)?)?'),
    # Any real-world URL (test-only hosts are still renamed).
    ('url', r'(?i)\b(?:https?|wss?|git|ssh)://(?=[a-z0-9])(?!(?:localhost|127\.0\.0\.1|'
     r'[^/\s"\']*\.test|[^/\s"\']*example\.(?:com|org|net))(?:[/:?#]|$))' +
     _URL_TAIL),
    ('ext_url', r'(?i)(?:\b(?:https?|git|ssh)://)?(?:www\.)?(?:' + _EXT_HOSTS +
     r')/' + _URL_TAIL),
    ('repo', r'\b(?:github:)?@/(?:' + _GH_REPOS + r')(?![\w-])(?:\.git)?'
     r'(?:[#/]' + _URL_TAIL + r')?'),
    ('host', r'(?<![A-Za-z0-9_-])(?:[a-z0-9-]+\.)*[a-z0-9-]*@'
     r'[a-z0-9-]*(?:\.[a-z0-9-]+)*\.(?:com|net|org|io|app|software|dev|onion)'
     r'(?![A-Za-z0-9_-])(?:/' + _URL_TAIL + r')?'),
    ('package', r'\@@(?:-intl)?/[A-Za-z0-9._-]+(?:/[A-Za-z0-9._$-]+)*|'
     r'npm_\@@_[A-Za-z0-9._-]+|'
     r'\@@\+[A-Za-z0-9._@+-]+'),
    ('app_id', r'\bcom\.@(?:\.[A-Za-z0-9_]+)+'),
    # Chromium's own names for the upstream search engine.
    ('chromium_api', r'\bSEARCH_ENGINE_@^\b'),
    ('crate', r'@[-_]miracl\w*'),
    ('header', r'(?i)\bx-@-[a-z0-9-]+|@@ServiceKey|@@-Payments-Environment'),
    ('sku', r'\b@-(?:[a-z]+-)*premium(?:-[a-z0-9]+)*|sku#@[\w-]*'),
    ('param', r'[?&][A-Za-z_]+=[A-Za-z_.]*@[\w.-]*|/v3/wallet/@|'
     r'@-(?:desktop|mobile)_ext'),
    ('tor', r'\btor-[^"\s]*@[^"\s]*'),
]


def _expand(pattern):
  # '@^' is the uppercase name, '@@' the capitalized one, '@' the lowercase
  # one ('\@' is a literal @).
  pattern = pattern.replace(r'\@', '\0').replace('@^', OLD.upper())
  pattern = pattern.replace('@@', OLD.capitalize()).replace('@', OLD)
  pattern = pattern.replace('\0', '@')
  m = re.match(r'\(\?([a-z]+)\)', pattern)
  return '(?%s:%s)' % (m.group(1), pattern[m.end():]) if m else pattern


ALLOWED_RE = re.compile('|'.join('(?P<%s>%s)' % (name, _expand(p))
                                 for name, p in _ALLOWED))
# Identifiers sharing a line with a licence notice are still renamed.
_IDENT_IN_NOTICE = re.compile(r'(?<=[_/])[%s%s]%s|[%s%s]%s(?=[_/])|%s' %
                              (OLD[0].upper(), OLD[0], OLD[1:],
                               OLD[0].upper(), OLD[0], OLD[1:], OLD.upper()))

SKIP_PREFIXES = ('third_party/rust/chromium_crates_io/vendor/',
                 'tools/crates/vendor/', 'third_party/boringtun/vendor/',
                 'third_party/wasm/vendor/')
SKIP_NAMES = re.compile(r'^(LICENSE|LICENCE|COPYING)(\.|$)', re.I)


def _case(m):
  s = m.group(0)
  if s.isupper():
    return NEW.upper()
  if s[0].isupper():
    return NEW.capitalize()
  return NEW


def rename_text(text):
  out, pos = [], 0
  for m in ALLOWED_RE.finditer(text):
    if not WORD.search(m.group(0)):
      continue
    out.append(WORD.sub(_case, text[pos:m.start()]))
    span = m.group(0)
    if m.lastgroup == 'notice':
      span = _IDENT_IN_NOTICE.sub(_case, span)
    out.append(span)
    pos = m.end()
  out.append(WORD.sub(_case, text[pos:]))
  return ''.join(out)


def rename_path(path):
  if is_skipped(path):
    return path
  return '/'.join(rename_text(part) for part in path.split('/'))


def is_skipped(path):
  return (path.startswith(SKIP_PREFIXES) or
          bool(SKIP_NAMES.match(os.path.basename(path))))


def _tracked():
  out = subprocess.run(['git', 'ls-files', '-z'], cwd=ROOT, check=True,
                       capture_output=True).stdout
  return [p.decode() for p in out.split(b'\0') if p]


def _read_text(path):
  with open(path, 'rb') as f:
    data = f.read()
  if b'\0' in data:
    return None
  try:
    return data.decode('utf-8')
  except UnicodeDecodeError:
    return None


def _files_mentioning():
  out = subprocess.run(['git', 'grep', '-lIzi', OLD], cwd=ROOT,
                       capture_output=True).stdout
  return {p.decode() for p in out.split(b'\0') if p}


def find_leftovers():
  """(path, line_number, line) for each occurrence outside allowed spans."""
  found = []
  mentioning = _files_mentioning()
  for path in _tracked():
    if is_skipped(path):
      continue
    if rename_path(path) != path:
      found.append((path, 0, '<path>'))
    if path not in mentioning:
      continue
    full = os.path.join(ROOT, path)
    if os.path.islink(full) or not os.path.isfile(full):
      continue
    text = _read_text(full)
    if text is None:
      continue
    for i, line in enumerate(text.split('\n'), 1):
      if ('Copyright' not in line and WORD.search(line) and
          rename_text(line) != line):
        found.append((path, i, line.strip()[:160]))
  return found


def apply():
  files = _tracked()
  for path in files:
    full = os.path.join(ROOT, path)
    if is_skipped(path) or os.path.islink(full) or not os.path.isfile(full):
      continue
    text = _read_text(full)
    if text is not None and WORD.search(text):
      new = rename_text(text)
      if new != text:
        with open(full, 'w', encoding='utf-8', newline='') as f:
          f.write(new)
  for path in files:
    new = rename_path(path)
    if new != path and os.path.lexists(os.path.join(ROOT, path)):
      os.makedirs(os.path.dirname(os.path.join(ROOT, new)), exist_ok=True)
      subprocess.run(['git', 'mv', '-k', path, new], cwd=ROOT, check=True)


def main():
  mode = sys.argv[1] if len(sys.argv) > 1 else 'check'
  if mode == 'apply':
    apply()
    return 0
  leftovers = find_leftovers()
  for path, line, text in leftovers:
    print('%s:%d: %s' % (path, line, text))
  return 1 if leftovers else 0


if __name__ == '__main__':
  sys.exit(main())

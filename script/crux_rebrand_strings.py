#!/usr/bin/env python3
# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""Rebrand user-visible product-name strings from "Brave" to "Crux".

Only message text in GRIT string resources (.grd/.grdp) and their
translations (.xtb) is touched. URLs, identifiers, pref names, histogram
names, copyright headers and third-party service names that Brave Software
operates (Brave Search, Brave Rewards, ...) are left alone on purpose:
rewriting those breaks networking, update checks, filter lists and licensing.

GRIT derives every translation id from the English source text, so changing
the English text orphans the translation. This script computes each message
id before and after the edit and rewrites the matching <translation id=...>
entries, so localized builds keep their translations.

Usage (from src/brave):  python3 script/crux_rebrand_strings.py [--check]
"""

import glob
import os
import re
import sys

BRAVE_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
SRC_ROOT = os.path.dirname(BRAVE_ROOT)
sys.path.insert(0, os.path.join(SRC_ROOT, 'tools', 'grit'))

from grit import grd_reader  # pylint: disable=import-error,wrong-import-position
from grit.node import message as message_node  # pylint: disable=import-error,wrong-import-position

STRING_GRDS = [
    'app/brave_strings.grd',
    'app/brave_strings_override.grd',
    'app/brave_generated_resources.grd',
    'app/generated_resources.grd',
    'app/generated_resources_override.grd',
    'components/components_brave_strings.grd',
    'components/components_strings.grd',
    'components/components_strings_override.grd',
    'components/resources/brave_components_strings.grd',
    'components/privacy_sandbox_strings.grd',
    'components/privacy_sandbox_strings_override.grd',
    'extensions/strings/extensions_strings.grd',
    'extensions/strings/extensions_strings_override.grd',
]

# Names of services operated by Brave Software. They keep their real name:
# calling them "Crux ..." would misattribute a third-party service.
KEEP_SUFFIXES = (
    'Software', 'Search', 'Rewards', 'Wallet', 'Talk', 'VPN', 'News', 'Leo',
    'Ads', 'Firewall', 'Sync', 'Creators', 'Origin', 'Private Ads',
    'Account', 'Premium', 'Support', 'Community', 'Help Center', 'Today',
    'Education', 'Translate', 'Safe Browsing', 'Firewall + VPN', 'Playlist',
    'Rewards’', "Rewards'", 'Shields Stats', 'Ad', 'Survey',
)
_KEEP = '|'.join(re.escape(s) for s in sorted(KEEP_SUFFIXES, key=len,
                                               reverse=True))
# "Brave" as a standalone capitalized word; not inside URLs/identifiers
# (preceded by . / @ _ - or a letter) and not one of the service names.
BRAVE_WORD = re.compile(
    r'(?<![\w./@\-$])Brave(?![\w@/])(?!\.\w)(?!\s+(?:' + _KEEP + r')\b)')


class _Defines(dict):
  # Message ids do not depend on <if> conditions; treat unknown vars as False.
  def __contains__(self, key):
    return True

  def __missing__(self, key):
    return False


GRIT_DEFINES = _Defines({
    '_google_chrome': False, '_is_chrome_for_testing_branded': False,
    'reven': False, 'use_titlecase': False, 'is_desktop_android': False,
    'enable_extensions': True, 'enable_extensions_core': True,
    'enable_glic': False, 'enable_pdf': True, 'enable_print_preview': True,
    'chromeos_ash': False, 'is_chromeos': False, 'is_android': False,
    'use_ozone': True, 'enable_supervised_users': True,
    'enable_vr': False, 'toolkit_views': True,
})


# Translations inflect the name ("Braven", "Braveની", "I-Brave"), so a
# translated occurrence may be glued to suffixes or hyphens; it still must not
# be part of a URL/identifier such as brave.com or BraveSoftware.
BRAVE_WORD_TRANSLATED = re.compile(
    r'(?<![A-Za-z0-9_./@$])Brave(?![A-Z0-9_@/])(?!\.\w)(?!\s+(?:' + _KEEP + r')\b)')


def rebrand_text(text):
  return BRAVE_WORD.sub('Crux', text)


def rebrand_translation(text):
  return BRAVE_WORD_TRANSLATED.sub('Crux', text)


MESSAGE_RE = re.compile(r'(<message\b[^>]*>)(.*?)(</message>)', re.S)
TRANSLATION_RE = re.compile(
    r'<translation id="(\d+)"([^>]*)>(.*?)</translation>', re.S)


def rebrand_grd_source(content):
  """Rewrites only the body of each <message> (and its desc attribute)."""

  def fix(m):
    head = re.sub(r'desc="([^"]*)"',
                  lambda d: 'desc="%s"' % rebrand_text(d.group(1)), m.group(1))
    return head + rebrand_text(m.group(2)) + m.group(3)

  return MESSAGE_RE.sub(fix, content)


def message_ids(grd_path):
  # Some upstream-copied .grd files reference platform parts (e.g. ChromeOS)
  # that are not checked in here; stub them for the parse only.
  from grit import exception  # pylint: disable=import-error,import-outside-toplevel
  stubs = []
  try:
    for _ in range(50):
      try:
        root = grd_reader.Parse(grd_path, debug=False, defines=GRIT_DEFINES)
        break
      except exception.FileNotFound as e:
        missing = str(e).split(': ', 1)[1].strip()
        if not missing.endswith('.grdp') or os.path.exists(missing):
          raise
        with open(missing, 'w', encoding='utf-8') as f:
          f.write('<?xml version="1.0" encoding="utf-8"?><grit-part/>')
        stubs.append(missing)
  finally:
    for stub in stubs:
      os.remove(stub)
  ids = {}
  for node in root.Preorder():
    if isinstance(node, message_node.MessageNode):
      ids[node.attrs['name']] = node.GetCliques()[0].GetId()
  return root, ids


def grd_part_files(grd_path):
  """The grd plus every .grdp it pulls in (recursively)."""
  files = [grd_path]
  queue = [grd_path]
  while queue:
    path = queue.pop()
    with open(path, encoding='utf-8') as f:
      for part in re.findall(r'<part\s+file="([^"]+)"', f.read()):
        p = os.path.normpath(os.path.join(os.path.dirname(path), part))
        if os.path.exists(p) and p not in files:
          files.append(p)
          queue.append(p)
  return files


def xtb_files(root, grd_path):
  out = []
  for node in root.Preorder():
    if node.name == 'file' and node.parent.name == 'translations':
      p = os.path.normpath(
          os.path.join(os.path.dirname(grd_path), node.attrs['path']))
      if os.path.exists(p):
        out.append(p)
  return out


def main():
  check_only = '--check' in sys.argv
  changed_files = 0
  remapped = 0
  for rel in STRING_GRDS:
    grd = os.path.join(BRAVE_ROOT, rel)
    if not os.path.exists(grd):
      continue
    try:
      root, old_ids = message_ids(grd)
    except Exception as e:  # pylint: disable=broad-except
      print('%s: SKIPPED (grit could not parse: %s)' % (rel, e))
      continue
    xtbs = xtb_files(root, grd)
    originals = {}
    for path in grd_part_files(grd):
      with open(path, encoding='utf-8') as f:
        content = f.read()
      new = rebrand_grd_source(content)
      if new != content:
        originals[path] = content
        with open(path, 'w', encoding='utf-8') as f:
          f.write(new)
    if not originals:
      continue
    try:
      _, new_ids = message_ids(grd)
    except Exception:
      for path, content in originals.items():
        with open(path, 'w', encoding='utf-8') as f:
          f.write(content)
      raise
    id_map = {
        old_ids[n]: new_ids[n]
        for n in old_ids if n in new_ids and old_ids[n] != new_ids[n]
    }
    for xtb in xtbs:
      with open(xtb, encoding='utf-8') as f:
        content = f.read()

      def fix(m):
        tid = id_map.get(m.group(1))
        if tid is None:
          return m.group(0)
        return '<translation id="%s"%s>%s</translation>' % (
            tid, m.group(2), rebrand_translation(m.group(3)))

      new = TRANSLATION_RE.sub(fix, content)
      if new != content:
        originals[xtb] = content
        with open(xtb, 'w', encoding='utf-8') as f:
          f.write(new)
    remapped += len(id_map)
    changed_files += len(originals)
    print('%s: %d messages rebranded, %d files' %
          (rel, len(id_map), len(originals)))
    if check_only:
      for path, content in originals.items():
        with open(path, 'w', encoding='utf-8') as f:
          f.write(content)
  print('total: %d messages, %d files%s' %
        (remapped, changed_files, ' (check only, reverted)' if check_only
         else ''))
  return 1 if check_only and changed_files else 0


if __name__ == '__main__':
  sys.exit(main())

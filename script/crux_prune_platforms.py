#!/usr/bin/env python3
# Copyright (c) 2026 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.
"""Prune crux-core down to what a Linux (Arch) desktop build needs.

Crux ships only on Arch Linux. This removes, from src/crux:
  * macOS / Windows only code, build rules, installers, updaters, signing,
  * Chromium patches that only touch macOS / Windows files,
  * deb / rpm (Ubuntu, Fedora, openSUSE) installer branding and patches,
  * Android and iOS trees and their Chromium patches.

Vendored/third-party code and dev tooling are left alone. The run is
idempotent: re-run it after every upstream crux-core merge (upstream keeps
editing these files, which shows up as modify/delete conflicts; resolve them
by re-running this script).

Safety: a file is only removed if the Linux build does not use it. "Used" =
listed as a source/input of any target in a Linux `gn gen` graph, or read as a
header by an actual Linux compile (siso deps log). Pass the out dir of a
completed Linux build with --out-dir.

Usage (from src/crux):
  python3 script/crux_prune_platforms.py --out-dir ../out/Release [--apply]
"""

import argparse
import json
import os
import re
import subprocess
import sys

CRUX = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
SRC = os.path.dirname(CRUX)

# Never touched: other platforms we do not prune, vendored code, dev tooling
# (tools/cr imports its Windows/Xcode toolchain modules unconditionally).
EXCLUDE = re.compile(r'(^|/)(third_party|vendor|node_modules)/|^tools/|^\.')

# Android and iOS: whole trees plus platform-suffixed files elsewhere.
MOBILE = re.compile(
    r'(^|/)(ios|android|crux-ios)/|^third_party/android_deps/|'
    r'_(ios|android)(_[a-z_]*test)?\.(h|cc|mm|m|py|gn|gni)$|'
    r'\.(java|kt|swift|gradle|aidl|xcconfig|storyboard|pbxproj|'
    r'entitlements)$')

PLATFORM_DIRS = re.compile(
    r'(^|/)(mac|win|cocoa|sparkle|keystone|omaha|mini_installer|gcapi|'
    r'launcher_support|win_build_output)/|'
    r'^updater/|^installer/(setup|util|mac)/|'
    r'^chromium_src/chrome/(updater|installer/(setup|util|mac))/|'
    r'^chrome/(updater|installer/(setup|util|mac))/')
PLATFORM_FILES = re.compile(
    r'_(mac|win|cocoa)(_[a-z_]*test)?\.(h|cc|mm|m|py)$|'
    r'\.(mm|m|rc|xib|icns|plist|wxs|ps1|bat|cmd|vcxproj)$')
# deb/rpm/snap/flatpak packaging (Ubuntu, Fedora, openSUSE, ...).
DISTRO = re.compile(
    r'^(chromium_src/)?chrome/installer/linux/|^installer/linux/|'
    r'^chromium_src/chrome/app/resources/manpage\.1\.in$')
# Release tooling only invoked from macOS/Windows build rules.
EXTRA_FILES = {'script/sign_binaries.py', 'script/signing_helper.py'}

# The Linux graph legitimately references the deb/rpm installer targets; they
# go away together with these files, so their references do not protect them.
DISTRO_TARGETS = ('//chrome/installer/linux',)


def is_candidate(path):
  # Cargo checksums every file of a vendored crate; removing one breaks it.
  if '/vendor/' in path:
    return False
  if MOBILE.search(path):
    return True
  if EXCLUDE.search(path):
    return False
  return bool(path in EXTRA_FILES or PLATFORM_DIRS.search(path)
              or PLATFORM_FILES.search(path) or DISTRO.search(path))


def git(*args, cwd=CRUX):
  r = subprocess.run(['git', *args], cwd=cwd, capture_output=True, text=True)
  if r.returncode:
    sys.exit('git %s failed: %s' % (args[0], r.stderr.strip()))
  return r.stdout


def linux_used_files(out_dir):
  """Paths (relative to src/) the Linux build reads."""
  used = set()
  gn = os.path.join(SRC, 'buildtools', 'linux64', 'gn')
  for what in ('sources', 'inputs', 'public'):
    out = subprocess.run([gn, 'desc', out_dir, '//*', what, '--format=json'],
                         cwd=SRC, check=True, capture_output=True,
                         text=True).stdout
    for label, info in json.loads(out).items():
      if label.startswith(DISTRO_TARGETS):
        continue
      for f in info.get(what, []) or []:
        if isinstance(f, str) and f.startswith('//'):
          used.add(f[2:])
  # Every BUILD.gn/.gni GN loaded for this Linux config (imports included).
  with open(os.path.join(SRC, out_dir, 'build.ninja.d'), encoding='utf-8') as f:
    for tok in f.read().split():
      if tok.startswith('../../'):
        used.add(os.path.normpath(tok[6:]))
  siso = os.path.join(SRC, 'third_party', 'siso', 'cipd', 'siso')
  deps = subprocess.run([siso, 'query', 'deps', '-C', out_dir], cwd=SRC,
                        capture_output=True, text=True).stdout
  n = 0
  for line in deps.splitlines():
    line = line.strip()
    if line.startswith('../../'):
      used.add(os.path.normpath(line[6:]))
      n += 1
  if n == 0:
    sys.exit('error: no compile deps in %s; build it first' % out_dir)
  # The deb/rpm installer is removed as a unit (BUILD.gn hook + branding), so
  # GN loading it does not protect it.
  return {p for p in used
          if not DISTRO.search(p[len('crux/'):] if p.startswith('crux/')
                               else p)}


def patch_target(patch_path):
  with open(patch_path, encoding='utf-8', errors='replace') as f:
    m = re.match(r'diff --git a/(\S+)', f.readline())
  return m.group(1) if m else None


def drop_dangling_imports():
  """Removes import("//crux/...") lines whose target no longer exists."""
  imp = re.compile(r'^[ \t]*import\("//crux/([^"]+)"\)[ \t]*\n', re.M)
  for path in git('ls-files', '*.gn', '*.gni').splitlines():
    full = os.path.join(CRUX, path)
    if not os.path.exists(full):
      continue
    with open(full, encoding='utf-8') as f:
      content = f.read()
    new = imp.sub(
        lambda m: m.group(0)
        if os.path.exists(os.path.join(CRUX, m.group(1))) else '', content)
    if new != content:
      with open(full, 'w', encoding='utf-8') as f:
        f.write(new)
      print('  dropped dangling import(s) in ' + path)


def main():
  ap = argparse.ArgumentParser()
  ap.add_argument('--out-dir', required=True,
                  help='out dir of a completed Linux build')
  ap.add_argument('--apply', action='store_true')
  args = ap.parse_args()
  out_dir = os.path.relpath(os.path.abspath(args.out_dir), SRC)

  used = linux_used_files(out_dir)
  remove, kept = [], []

  for path in git('ls-files').splitlines():
    if path.startswith('patches/') or not is_candidate(path):
      continue
    (kept if 'crux/' + path in used else remove).append(path)

  # GN never lists BUILD.gn/.gni/DEPS as sources; keep them wherever a file in
  # the same directory is still used by Linux.
  kept_dirs = {os.path.dirname(k) for k in kept}
  build_file = re.compile(r'(^|/)(BUILD\.gn|DEPS|[^/]+\.gni)$')
  for path in [r for r in remove
               if build_file.search(r) and os.path.dirname(r) in kept_dirs]:
    remove.remove(path)
    kept.append(path + ' (build file of a used directory)')

  revert_upstream = []
  stale_patchinfo = []
  for name in sorted(os.listdir(os.path.join(CRUX, 'patches'))):
    if not name.endswith('.patch'):
      continue
    target = patch_target(os.path.join(CRUX, 'patches', name))
    if not target or not is_candidate(target):
      continue
    if target in used:
      kept.append('patches/' + name + ' (' + target + ')')
      continue
    remove.append('patches/' + name)
    info = os.path.join(CRUX, 'patches',
                        name[:-len('.patch')] + '.patchinfo')
    if os.path.exists(info):
      stale_patchinfo.append(info)  # generated by apply_patches, untracked
    revert_upstream.append(target)

  print('remove %d files (%d upstream files to un-patch); keep %d used by '
        'the Linux build' % (len(remove), len(revert_upstream), len(kept)))
  for k in kept:
    print('  keep (used on Linux): ' + k)
  if not args.apply:
    for r in remove:
      print('  would remove: ' + r)
    return 0

  for i in range(0, len(remove), 500):
    git('rm', '-q', '-f', '--', *remove[i:i + 500])
  drop_dangling_imports()
  for info in stale_patchinfo:
    os.remove(info)
  # Restore the un-patched upstream files so the Chromium tree matches the
  # remaining patch set.
  for target in revert_upstream:
    tracked = subprocess.run(['git', 'ls-files', '--error-unmatch', target],
                             cwd=SRC, capture_output=True).returncode == 0
    if tracked:
      git('checkout', '--', target, cwd=SRC)
    elif os.path.exists(os.path.join(SRC, target)):
      os.remove(os.path.join(SRC, target))
  return 0


if __name__ == '__main__':
  sys.exit(main())

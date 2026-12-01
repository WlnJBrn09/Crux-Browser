# Contributing to Crux Browser

Crux is a debloated, keyboard-first Chromium fork for **Arch Linux / Wayland**.
This repository is the browser source; upstream Chromium is fetched into the
parent `src/` directory by `pnpm run init`.

## Ground rules

- **Arch Linux only.** macOS, Windows, Android, and iOS code is pruned from the
  tree. Don't reintroduce it; `script/crux_prune_platforms.py` re-applies the
  prune after an upstream merge.
- **Never edit the Chromium tree (`../`) directly.** Every change to Chromium
  must be a patch in `patches/` (see below). A sync reverts untracked edits
  without warning.
- **Keep the Crux name.** Inherited paths, identifiers, and strings carry the
  Crux name. The upstream name survives only in licence notices, external
  hostnames/URLs, third-party package names, and server-expected header/SKU
  values. After an upstream merge run
  `python3 script/crux_rename_upstream.py apply`, then regenerate patches;
  `check` lists anything left over.
- **Keep comments and commit messages succinct** — the essential "why" only.

## Patch workflow

```bash
# edit a file in the Chromium tree (../), then record it:
node ./build/commands/scripts/commands.js update_patches <path-relative-to-src>
```

## Before opening a pull request

Run the verification suite (policy, branding, patch, localization, prune, and
build-artifact checks):

```bash
python3 test/debloat_defaults_test.py -v
# or: pnpm run test:crux
```

If you touched C++ defaults or Crux Mouse math, also build and run the compiled
unit tests:

```bash
node ./build/commands/scripts/build.ts --target=crux/test:crux_defaults_unittests
../out/Release/crux_defaults_unittests
```

CI (`.github/workflows/crux-verify.yml`) runs the suite and a packaging lint on
pushes and pull requests.

## Version bumps

`pkgver` in `packaging/arch/PKGBUILD` must match `version` in `package.json`.
After bumping `package.json`, resync:

```bash
python3 build/util/version.py update --crux-version <x.y.z> ../chrome/VERSION
python3 build/util/version.py gen ../chrome/VERSION
```
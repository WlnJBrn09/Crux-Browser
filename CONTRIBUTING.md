# Contributing to Crux Browser

Crux is a debloated, keyboard-first Chromium fork for **Arch Linux / Wayland**.
This repository is the browser source; upstream Chromium is fetched into the
parent `src/` directory by `pnpm run init`.

## Ground rules

- **Linux x64 only.** Crux ships as Arch and Debian/Ubuntu packages built from
  one Linux build. macOS, Windows, Android, and iOS code is pruned from the
  tree. Don't reintroduce it; `crux-tools prune-platforms` re-applies the
  prune after an upstream merge.
- **Never edit the Chromium tree (`../`) directly.** Every change to Chromium
  must be a patch in `patches/` (see below). A sync reverts untracked edits
  without warning.
- **Keep the Crux name.** Inherited paths, identifiers, and strings carry the
  Crux name. The upstream name survives only in licence notices, external
  hostnames/URLs, third-party package names, and server-expected header/SKU
  values. After an upstream merge run
  `cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- rename-upstream apply`, then regenerate patches;
  `check` lists anything left over.
- **Keep comments and commit messages succinct** — the essential "why" only.

## AI-assisted contributions

AI tools are welcome. If one wrote or changed any of the code, docs, or
commit messages in a pull request, disclose it in the PR description's
**AI disclosure** section:

- **Label** — the model exactly as the tool names it (e.g. `Claude Opus 5.5`,
  `kimi-k3.1-pro`). List every model that contributed.
- **Harness** — the tool that ran it (e.g. Claude Code, OpenCode, Cursor,
  a chat window).
- **What it did** — one line, e.g. "wrote the controller change; I wrote the
  tests".

You are responsible for an AI-assisted change the same as for any other:
read every line, run the checks below, and be ready to explain it in review.
Pull requests that use AI without this disclosure will be closed.

## Patch workflow

```bash
# edit a file in the Chromium tree (../), then record it:
node ./build/commands/scripts/commands.js update_patches <path-relative-to-src>
```

## Before opening a pull request

Run the verification suite (policy, branding, patch, localization, prune, and
build-artifact checks):

```bash
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- verify -v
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
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- version update --crux-version <x.y.z> ../chrome/VERSION
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- version gen ../chrome/VERSION
```
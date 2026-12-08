![Crux Browser](./docs/images/crux.svg)

# Crux Browser

[![Crux Verification](https://github.com/WlnJBrn09/Crux-Browser/actions/workflows/crux-verify.yml/badge.svg)](https://github.com/WlnJBrn09/Crux-Browser/actions/workflows/crux-verify.yml)

Crux Browser is a debloated, keyboard-first, distraction-free Chromium browser
(Chromium 159) for **Arch Linux / Wayland**. It strips out crypto, ads, AI
assistants, news feeds, VPN/Talk/Tor/Rewards services, and telemetry at compile
time, and paints itself with your desktop's theme: square, monospace and in
your colors.

This repository **is** the browser source: build config, UI, components,
branding, Chromium patches, localization, and tests live at the root. Upstream
Chromium is fetched alongside it (into the parent `src/` directory) by the
build bootstrap, the same way [`brave/brave-core`](https://github.com/brave/brave-core)
builds on Chromium.

## Install (Arch Linux)

Build the browser, then build and install the package (details in
[`packaging/arch/README.md`](packaging/arch/README.md)):

```bash
packaging/arch/stage-dist.sh        # after a Release build exists
cd packaging/arch && makepkg -si
```

The package installs to `/opt/crux-browser`, with a launcher at
`/usr/bin/crux-browser`, a desktop entry, and hicolor icons. Per-user flags go
in `~/.config/crux-browser-flags.conf`.

## Getting the source & building

You need [`depot_tools`](https://commondatastorage.googleapis.com/chrome-infra-docs/flat/depot_tools/docs/html/depot_tools_tutorial.html#_setting_up)
on your `PATH`, a Rust toolchain (`rust` / `cargo`, e.g. `pacman -S rust` on
Arch Linux), and the Node.js version pinned in `package.json`. The repo must
be checked out into `src/crux` inside a project folder; the bootstrap fetches
Chromium into the sibling `src/` directory (tens of gigabytes — allow time).

```bash
git clone https://github.com/WlnJBrn09/Crux-Browser path-to-project/src/crux
cd path-to-project/src/crux
pnpm run init          # fetch Chromium (pinned to 159.0.8154.18) + dependencies
pnpm run build         # Component build by default; outputs ../out/Component/crux
```

For a release build (static, DCHECKs off — what users run):

```bash
pnpm run build Release
```

All build commands run from the repo root. To build a specific target directly:

```bash
node ./build/commands/scripts/build.ts --target=crux:crux
node ./build/commands/scripts/build.ts --target=crux/test:crux_defaults_unittests
```

## Core Design & Defaults

### Compile-Time Debloating (Hardened)
All non-browser services are disabled by default **and** enforced via GN
`assert(...)` guards in their respective `buildflags.gni` files, pinned in
`build/args/crux_defaults.gni`, and verified via `static_assert` in
`test/crux_defaults_unittest.cc`:

| Category | Buildflags / Features |
| --- | --- |
| Crypto & Ads | `enable_crux_rewards = false`, `enable_crux_ads = false`, `enable_crux_wallet = false`, `deprecate_ipfs = true`, Decentralized DNS disabled |
| AI, Feeds & Services | `enable_ai_chat = false`, `enable_local_ai = false`, `enable_crux_news = false`, `enable_crux_talk = false`, `enable_crux_vpn_v1/v2 = false`, `enable_crux_education = false`, `enable_tor = false` |
| Telemetry & Sponsored UI | `enable_crux_stats_updater = false`, `enable_web_discovery = false`, `enable_web_discovery_native = false`, P3A disabled & notice suppressed, referrals disabled, SKUs disabled, NTP takeover wallpapers disabled |

Attempting to override any of these flags back to `true` fails `gn gen`
immediately.

### Zen Chrome, Tab Modes & Keyboard-First UX
- **Your desktop's theme:** Crux has no themes of its own. It reads
  `~/.config/crux-browser/colors.toml`, or else Omarchy's current theme
  (`~/.local/state/omarchy/current/theme/colors.toml`), and repaints live when
  it changes: the background, foreground and accent land exactly on the UI's
  page, text and interactive colors, and the light/dark `mode` sets the color
  scheme for the UI and for web pages. Without either file it follows the
  desktop's light/dark setting and accent color (xdg-desktop-portal). The
  format is Omarchy's: `key = "#rrggbb"` lines for at least `background`,
  `foreground` and `accent` (or `blue`), plus optional `mode = "dark"`.
- **Square and monospace:** no rounded corners anywhere (menus, bubbles, tabs,
  fields, web contents); a hairline frame around the address bar that turns
  the accent color while editing; the active tab carries an accent bar. All UI
  text, including settings and internal pages, is set in
  [OpenMono Kinky](https://github.com/anomalyco/openmono) (SIL OFL), bundled
  with the browser.
- **Six tab layouts** (`crux.tabs.crux_tab_mode`), switched with **`Ctrl+L`**
  (a menu: arrows move, even with Ctrl still held; Enter picks) or under
  *Settings → Appearance → Tab layout*:
  1. **Horizontal** — always-visible horizontal tab strip.
  2. **Crux Horizontal** — horizontal strip and toolbar hidden until the
     pointer reaches the top (focus mode).
  3. **Vertical** — always-visible vertical tab rail.
  4. **Crux Vertical** *(default)* — vertical rail on the left, hidden until the
     pointer reaches the edge.
  5. **Safari** — toolbar on top, then the bookmarks bar, then the tabs: they
     share the full window width, with the favicon and title centered and the
     close button at the leading edge.
  6. **Crux Safari** — the Safari layout, hidden until the pointer reaches the
     top.
- **Minimal Toolbar & Bookmark Bar:** Extensions puzzle button hidden from the
  top toolbar (accessible via Settings), share/bookmarks/side-panel buttons
  hidden, no sidebar, wide location bar enabled, and the bookmark bar shown by
  default (`BookmarkBarVisibilityState::kAlwaysShow`, via
  `patches/components-bookmarks-browser-bookmark_utils.cc.patch`).
- **Fixed content blocking:** there is no Shields button or settings page.
  Ads and trackers are blocked at the standard level, fingerprinting and
  cross-site cookies at their defaults, and embedded Facebook and LinkedIn
  posts are blocked while X posts are allowed. Per-site exceptions from older
  versions are cleared.
- **Zen New Tab Page:** Centered monospace date/clock, full-width search/URL
  box and keyboard shortcut bar (no suggested sites, news feed, stats,
  rewards, or sponsored backgrounds). All UI text goes through GRDP localization
  (`crux_settings_strings.grdp` and `crux_new_tab_page_strings.grdp`).
- **Keyboard Accelerators:**
  - `Ctrl+Alt+Space` — Command Palette (`IDC_COMMANDER`)
  - `Ctrl+L` — Tab layout menu (`IDC_SHOW_TAB_LAYOUT_MENU`)
  - `Alt+D` / `F6` — Focus URL bar
  - `Ctrl+Alt+T` — Split View (`IDC_NEW_SPLIT_TAB`)
  - `Ctrl+Alt+V` — Toggle Vertical Tab Rail (`IDC_TOGGLE_VERTICAL_TABS_EXPANDED`)
  - `Ctrl+M` — Mute Tab
  - `Ctrl+Shift+S` — Screenshot

### Crux Mouse (keyboard-driven real cursor)
Spec: [`CRUXMOUSE.md`](CRUXMOUSE.md). Settings: `crux://settings/cruxMouse`.

| Keys | Action |
| --- | --- |
| `Ctrl+Arrows` | Move the real cursor (diagonals normalized, accelerates while held) |
| `Ctrl+Space` | Left press/release; double-tap double-clicks |
| `Ctrl+Shift+Space` | Right-click |
| `Ctrl+Space` + arrows | Drag; releasing `Space` or `Ctrl`, pressing `Alt` or `Esc`, focus loss or the pointer leaving drops at once |

Moved aside for Crux Mouse: what `Ctrl+Arrows` did before (word jumps, and
word selection with `Shift`, in text; paragraph moves; tab reordering) is on
`Ctrl+Alt+Arrows`, which Crux Mouse hands on as `Ctrl+Arrows`. The Command
Palette moved from `Ctrl+Space` to `Ctrl+Alt+Space`.

Holding plain `Up`/`Down` on a page ramps the scroll step from
`crux.scroll.arrow_base_speed` to `crux.scroll.arrow_max_speed`; text fields,
`<select>`, ARIA widgets and pages that `preventDefault()` arrows are left alone.
See the spec for isolation, the Wayland protocols used, and known limits.

## Repository layout

- **This repo (`src/crux` at build time):** all Crux customizations — build
  config, browser UI, components, branding, patches, localization, and tests.
- **Chromium (`../`, i.e. `src/`):** upstream checkout pinned to tag
  `159.0.8154.18`. Do not commit direct edits there; keep all Chromium changes
  as patches in `patches/`.

## Toolchain & Configuration

- **Node.js:** `>=26.13.1 <27.0.0` (enforced with `"onFail": "error"` in
  `package.json`).
- **Rust / Cargo:** Required to build and run the host CLI (`tools/crux_tools/`,
  locked via `Cargo.lock`; the first build fetches crates from crates.io and
  subsequent runs reuse the compiled release binary) and to rebuild the PyO3
  Python extensions (`tools/crux_py/build.sh`).
- **Local build config (`.env`):**
  ```dotenv
  target_os=linux
  target_arch=x64
  default_build_config=Component
  ignore_patch_version_number=false
  ```

### Version Scheme
Crux uses a dual-version convention managed by
`crux-tools version` (`tools/crux_tools/`):
- `../chrome/VERSION.chromium` holds the upstream Chromium version
  (`159.0.8154.18`).
- `../chrome/VERSION` holds `MAJOR=159` (Chromium milestone) plus the Crux
  product version from `package.json` (`0.1.0`) in
  `MINOR=0 / BUILD=1 / PATCH=0`.
- `build/version.gni` is generated from both files and exposes
  `crux_version = "0.1.0"` and `chrome_version_string = "159.0.8154.18"`.

To resync versions after bumping `package.json`:
```bash
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- version update --crux-version 0.1.0 ../chrome/VERSION
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- version gen ../chrome/VERSION
```

## Verification & Testing

1. **Policy, Branding, Patch, Localization & Build-Artifact Suite (Rust):**
   ```bash
   cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- verify -v
   # or via package.json script:
   pnpm run test:crux
   ```
2. **Compiled C++ Unit Tests (`crux_defaults_unittests`):**
   Verifies all 16 buildflag `static_assert` invariants, live runtime pref /
   feature / bookmark defaults, the desktop palette parser, and the Crux Mouse
   defaults plus its
   motion, clamping, drag state machine, click counting and arrow-scroll ramp.
3. **CI:** `.github/workflows/crux-verify.yml` runs the verification suite and
   a packaging lint on pushes and pull requests.

## Platform Scope (Linux only)

The tree is pruned to what a Linux desktop build needs: macOS, Windows,
Android and iOS code, installers, updaters and signing, Chromium patches for
files only those platforms use, and the deb/rpm (Ubuntu/Fedora/openSUSE)
installer branding are gone. Arch packaging lives in `packaging/arch`; the
Debian/Ubuntu package (`packaging/debian`) is built from the same staged
payload, and `packaging/smoke-test.sh` install-tests both in containers.
Upstream keeps editing the removed files, so merges show modify/delete
conflicts; resolve them by re-running (after a Linux build exists):

```bash
cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- prune-platforms --out-dir ../out/Release --apply
```

The script only removes a file if the Linux build neither compiles, includes
nor GN-loads it. The verification suite fails if prunable files reappear.
Chromium's own tree (`../`) is an upstream checkout and is left intact.

## Naming

Every path, identifier and string inherited from upstream carries the Crux
name. The upstream name survives only where it names something external:
licence notices (MPL-2.0 requires keeping them), hostnames/URLs of servers and
sites run by others, third-party npm/crate names, and header/SKU/app-id values
those servers expect. After an upstream merge, run
`cargo run --release --quiet --manifest-path tools/crux_tools/Cargo.toml -- rename-upstream apply`, then regenerate patches;
`check` (run by the verification suite) lists anything left over.

## Patch Management

Any change to files in the Chromium tree (`../`, outside this repo) must be
recorded as a patch in `patches/`:

```bash
node ./build/commands/scripts/commands.js update_patches <path-relative-to-src>
```

For example, the default bookmark bar visibility override is stored at
`patches/components-bookmarks-browser-bookmark_utils.cc.patch`.

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md) for the patch workflow, naming rules,
and how to run the verification suite before opening a pull request.

## License & attribution

Crux Browser is licensed under the **Mozilla Public License 2.0**
([`LICENSE`](LICENSE)).

It is a derivative of Brave Software's
[`brave/brave-core`](https://github.com/brave/brave-core) (MPL-2.0) and
[Chromium](https://www.chromium.org) (BSD-3-Clause). Upstream copyright and
licence notices are preserved throughout the tree, as the MPL requires. The
Crux name replaces the upstream product name only in branding, paths, and
identifiers — never in licence notices, third-party package names, or the
hostnames and protocol values that external servers expect (see
[Naming](#naming)).
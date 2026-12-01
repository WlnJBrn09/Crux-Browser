# Crux Browser — Arch Linux package

Builds an installable `crux-browser-<version>-1-x86_64.pkg.tar.zst`
from a local Crux build tree.

## Build & install

From the Crux source repo (the Chromium checkout is its parent directory):

```bash
# 1. Build the browser (Release config: static, DCHECKs off; see release.args.gn)
cd ..                                   # the Chromium checkout (src/)
mkdir -p out/Release && cp crux/packaging/arch/release.args.gn out/Release/args.gn
buildtools/linux64/gn gen out/Release
PYTHONPATH=$PWD/crux/script third_party/siso/cipd/siso ninja -C out/Release crux:crux
cd crux

# 2. Stage the dist tarball next to the PKGBUILD
packaging/arch/stage-dist.sh

# 3. Build and install the Arch package
cd packaging/arch
makepkg -si
```

The package installs the runtime payload to `/opt/crux-browser`,
a launcher at `/usr/bin/crux-browser`, a desktop entry, and hicolor
icons. Per-user Chromium flags can be listed one per line in
`~/.config/crux-browser-flags.conf`.

## Notes

- Never package `out/Component`: it is a developer build with
  `dcheck_always_on=true`, so any internal debug assertion aborts the whole
  browser (e.g. opening a corrupted profile).
- `release.args.gn` keeps `crux_channel="development"` so the existing
  profile at `~/.config/CruxBrowser/Crux-Browser-Development` keeps working.

- `pkgver` in the PKGBUILD must match `version` in the repo's
  `package.json`; `stage-dist.sh` derives the tarball name
  from `package.json`, so bump both together.
- `sha256sums` are `SKIP` because the tarball is produced locally by
  `stage-dist.sh`, which prints its sha256 for verification.
- The SUID sandbox is installed as `chrome-sandbox` (mode 4755)
  inside `/opt/crux-browser`.
- The `dist/` staging directory and the generated tarball/package
  are build artifacts and are not committed (see `.gitignore`).

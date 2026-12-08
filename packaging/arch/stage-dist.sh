#!/usr/bin/env bash
# Stage a built Crux Browser out/ directory into a distributable tarball
# that packaging/arch/PKGBUILD consumes.
#
# Usage: packaging/arch/stage-dist.sh [--build-config Release]
# Run from the Crux source repo after building //crux:crux. The Chromium
# checkout is the parent directory (src/), e.g. from src/:
#   PYTHONPATH=$PWD/crux/script third_party/siso/cipd/siso ninja -C out/Release crux:crux
set -euo pipefail

# Release = static, DCHECKs off. Component is a dev build: DCHECK failures
# abort the browser, so it must not be shipped.
BUILD_CONFIG="${BUILD_CONFIG:-Release}"
while [[ $# -gt 0 ]]; do
  case "$1" in
    --build-config) BUILD_CONFIG="$2"; shift 2 ;;
    *) echo "unknown arg: $1" >&2; exit 2 ;;
  esac
done

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
SRC="$(cd "$ROOT/.." && pwd)"
OUT="$SRC/out/$BUILD_CONFIG"
# Pass the path as argv data, never interpolated into Python source: a
# checkout path containing a quote would otherwise inject code.
PKGVER="$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["version"])' "$ROOT/package.json")"
PKGBUILD_FILE="$ROOT/packaging/arch/PKGBUILD"
if [[ -f "$PKGBUILD_FILE" ]]; then
  PKGBUILD_VER="$(sed -n 's/^pkgver=//p' "$PKGBUILD_FILE" | head -n1)"
  if [[ "$PKGBUILD_VER" != "$PKGVER" ]]; then
    echo "error: packaging/arch/PKGBUILD pkgver ($PKGBUILD_VER) != package.json version ($PKGVER)" >&2
    echo "Update pkgver=$PKGVER in $PKGBUILD_FILE before staging." >&2
    exit 1
  fi
fi
DIST_NAME="crux-browser-$PKGVER-linux-x64"
STAGE="$ROOT/packaging/arch/dist/$DIST_NAME"
TARBALL="$ROOT/packaging/arch/$DIST_NAME.tar.gz"

[[ -x "$OUT/crux" ]] || { echo "error: $OUT/crux not found; build //crux:crux first" >&2; exit 1; }

echo "Staging $DIST_NAME from $OUT"
rm -rf "$ROOT/packaging/arch/dist"
mkdir -p "$STAGE"

# Runtime closure from the out/ root: executables, shared libraries,
# resource paks, V8 snapshots and ICU data.
cp -a "$OUT/crux" "$STAGE/"
cp -a "$ROOT/packaging/arch/crux-browser-register-desktop.py" "$STAGE/"
[[ -f "$OUT/crux_sandbox" ]] && cp -a "$OUT/crux_sandbox" "$STAGE/chrome-sandbox"
# Crashpad is spawned beside the browser; without it a crash takes the
# process down instead of writing a report.
[[ -f "$OUT/chrome_crashpad_handler" ]] && cp -a "$OUT/chrome_crashpad_handler" "$STAGE/"
find "$OUT" -maxdepth 1 -type f \( -name '*.so' -o -name '*.so.*' \) \
  ! -name '*.TOC' -exec cp -a {} "$STAGE/" \;
for f in "$OUT"/*.pak "$OUT"/*.dat "$OUT"/*.bin "$OUT"/*.json; do
  [[ -f "$f" ]] && cp -a "$f" "$STAGE/"
done
for d in locales fonts MEIPreload WidevineCdm hyphen-data angledata; do
  [[ -d "$OUT/$d" ]] && cp -a "$OUT/$d" "$STAGE/"
done
# Crux resource paks that GN leaves under gen/crux (not copied to root).
for f in "$OUT"/gen/crux/*.pak; do
  [[ -f "$f" && ! -f "$STAGE/$(basename "$f")" ]] && cp -a "$f" "$STAGE/"
done

# Product icons + licenses for the package.
mkdir -p "$STAGE/icons"
for size in 24 48 64 128 256; do
  cp -a "$ROOT/app/theme/crux/linux/product_logo_$size.png" \
    "$STAGE/icons/product_logo_$size.png"
done
cp -a "$ROOT/LICENSE" "$STAGE/LICENSE.crux-core" 2>/dev/null || true
cp -a "$SRC/LICENSE" "$STAGE/LICENSE.chromium" 2>/dev/null || true

tar -czf "$TARBALL" -C "$ROOT/packaging/arch/dist" "$DIST_NAME"
echo "Wrote $TARBALL ($(du -h "$TARBALL" | cut -f1))"
sha256sum "$TARBALL"

# Pin the sha256sums of every package source into the PKGBUILD so makepkg
# verifies the payload (including the setuid chrome-sandbox and the
# launcher) instead of installing an unverified tarball. Paths and digests
# travel as argv, not interpolated source. pkgver is left alone: the check
# above already requires it to match package.json.
python3 - "$PKGBUILD_FILE" \
  "$(sha256sum "$TARBALL" | cut -d' ' -f1)" \
  "$(sha256sum "$ROOT/packaging/arch/crux-browser.sh" | cut -d' ' -f1)" \
  "$(sha256sum "$ROOT/packaging/arch/crux-browser.desktop" | cut -d' ' -f1)" <<'PYEOF'
import re
import sys

pkgbuild, tarball_sum, launcher_sum, desktop_sum = sys.argv[1:5]
text = open(pkgbuild, encoding="utf-8").read()
sums_block = (
    f"sha256sums=('{tarball_sum}'\n"
    f"            '{launcher_sum}'\n"
    f"            '{desktop_sum}')"
)
text, n = re.subn(
    r"sha256sums=\('[^']*'\n\s*'[^']*'\n\s*'[^']*'\)", sums_block, text, count=1
)
assert n == 1, "sha256sums block not found in PKGBUILD"
open(pkgbuild, "w", encoding="utf-8", newline="\n").write(text)
print("Updated PKGBUILD: sha256sums pinned")
PYEOF

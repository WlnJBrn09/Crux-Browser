#!/usr/bin/env bash
# Build a Debian/Ubuntu package (amd64) from the payload that
# packaging/arch/stage-dist.sh stages. Run stage-dist.sh first.
#
# Usage: packaging/debian/build-deb.sh
# Output: packaging/debian/crux-browser_<version>_amd64.deb
#
# Uses dpkg-deb when present, otherwise assembles the archive with ar and
# tar, so it also works from an Arch host.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
VERSION="$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["version"])' "$ROOT/package.json")"
DIST="$ROOT/packaging/arch/dist/crux-browser-$VERSION-linux-x64"
[[ -x "$DIST/crux" ]] || { echo "error: $DIST not staged; run packaging/arch/stage-dist.sh" >&2; exit 1; }

WORK="$ROOT/packaging/debian/build"
PKG="$WORK/crux-browser"
OUT_DEB="$ROOT/packaging/debian/crux-browser_${VERSION}_amd64.deb"
rm -rf "$WORK" "$OUT_DEB"
mkdir -p "$PKG/DEBIAN" "$PKG/opt/crux-browser" "$PKG/usr/bin" \
  "$PKG/usr/share/applications" "$PKG/usr/share/doc/crux-browser"

cp -a "$DIST/." "$PKG/opt/crux-browser/"
rm -rf "$PKG/opt/crux-browser/icons" "$PKG/opt/crux-browser/LICENSE."*
# Chromium's SUID sandbox helper: root-owned (--root-owner-group) and 4755.
[[ -f "$PKG/opt/crux-browser/chrome-sandbox" ]] && chmod 4755 "$PKG/opt/crux-browser/chrome-sandbox"

install -m755 "$ROOT/packaging/arch/crux-browser.sh" "$PKG/usr/bin/crux-browser"
install -m644 "$ROOT/packaging/arch/crux-browser.desktop" "$PKG/usr/share/applications/crux-browser.desktop"
for size in 24 48 64 128 256; do
  install -Dm644 "$DIST/icons/product_logo_$size.png" \
    "$PKG/usr/share/icons/hicolor/${size}x${size}/apps/crux-browser.png"
done
for f in "$DIST"/LICENSE.*; do
  [[ -f "$f" ]] && install -m644 "$f" "$PKG/usr/share/doc/crux-browser/$(basename "$f")"
done

# Ubuntu 24.04's 64-bit-time_t packages (libasound2t64, libgtk-3-0t64, ...)
# Provide the old names, so one list covers Debian 12 and Ubuntu 22.04+.
INSTALLED_KB="$(du -sk --exclude=DEBIAN "$PKG" | cut -f1)"
cat > "$PKG/DEBIAN/control" <<EOF
Package: crux-browser
Version: $VERSION
Architecture: amd64
Maintainer: Crux Browser Project <https://github.com/WlnJBrn09/Crux-Browser>
Installed-Size: $INSTALLED_KB
Depends: ca-certificates, fonts-liberation, libasound2, libatk-bridge2.0-0, libatk1.0-0, libatspi2.0-0, libc6 (>= 2.31), libcairo2, libcups2, libdbus-1-3, libdrm2, libexpat1, libgbm1, libglib2.0-0, libgtk-3-0, libnspr4, libnss3, libpango-1.0-0, libudev1, libvulkan1, libx11-6, libxcb1, libxcomposite1, libxdamage1, libxext6, libxfixes3, libxkbcommon0, libxrandr2, libxslt1.1, xdg-utils
Recommends: libva2, pipewire
Suggests: libnotify4
Section: web
Priority: optional
Homepage: https://github.com/WlnJBrn09/Crux-Browser
Description: Debloated, keyboard-first Chromium browser
 Crux Browser is a Chromium-based browser without crypto, ads, AI, or
 telemetry, with a keyboard-driven real cursor (Crux Mouse).
EOF

if command -v dpkg-deb >/dev/null; then
  dpkg-deb --root-owner-group -Zxz --build "$PKG" "$OUT_DEB"
else
  # A .deb is an ar archive of debian-binary, control.tar and data.tar.
  # Every entry is owned by root, like dpkg-deb --root-owner-group.
  tarflags=(--owner=0 --group=0 --numeric-owner --sort=name --format=gnu)
  (cd "$PKG/DEBIAN" && tar "${tarflags[@]}" -cJf "$WORK/control.tar.xz" ./control)
  (cd "$PKG" && tar "${tarflags[@]}" --exclude=./DEBIAN -cJf "$WORK/data.tar.xz" .)
  printf '2.0\n' > "$WORK/debian-binary"
  (cd "$WORK" && ar rc "$OUT_DEB" debian-binary control.tar.xz data.tar.xz)
fi
rm -rf "$WORK"
echo "Wrote $OUT_DEB ($(du -h "$OUT_DEB" | cut -f1))"

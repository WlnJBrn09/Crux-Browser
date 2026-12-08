#!/usr/bin/env bash
# Render every product logo PNG from app/theme/crux/product_logo.svg (and the
# _mono variant). Each existing PNG is redrawn at its own size, so the set of
# files and sizes stays what the .grd files expect. Every channel and the
# crux_origin variant get the same logo.
#
# Needs rsvg-convert and ImageMagick. Usage: app/theme/render_product_logos.sh
set -euo pipefail

THEME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
LOGO="$THEME/crux/product_logo.svg"
MONO="$THEME/crux/product_logo_mono.svg"
FONT="$THEME/../../resources/fonts/openmono_kinky/OpenMonoKinky-SemiBold.ttf"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# Square logo with a 1/16 margin, so it sits like other app icons.
square() {
  local svg="$1" size="$2" out="$3"
  local inner=$(( size - 2 * (size / 16) ))
  rsvg-convert -w "$inner" -h "$inner" "$svg" -o "$TMP/l.png"
  magick "$TMP/l.png" -background none -gravity center \
    -extent "${size}x${size}" "PNG32:$out"
}

# Logo followed by the word "Crux", filling width x height.
wordmark() {
  local out="$1" w="$2" h="$3" color="$4"
  rsvg-convert -w "$h" -h "$h" "$LOGO" -o "$TMP/l.png"
  magick -background none -fill "$color" -font "$FONT" \
    -pointsize "$(( h * 3 / 4 ))" label:Crux "$TMP/t.png"
  magick "$TMP/l.png" \( -size "$(( h / 4 ))x$h" xc:none \) "$TMP/t.png" \
    -background none -gravity center +append -resize "${w}x${h}" \
    -gravity west -extent "${w}x${h}" "PNG32:$out"
}

while IFS= read -r -d '' f; do
  read -r w h < <(magick identify -format '%w %h\n' "$f[0]")
  case "$(basename "$f")" in
    product_logo_name_*white*|product_logo_white*)
      wordmark "$f" "$w" "$h" white ;;
    product_logo_name_*)
      wordmark "$f" "$w" "$h" '#1A1B26' ;;
    *_mono.png)
      rsvg-convert -w "$w" -h "$h" "$MONO" -o "$TMP/m.png"
      magick "$TMP/m.png" -fill black -colorize 100 "PNG32:$f" ;;
    *)
      square "$LOGO" "$w" "$f" ;;
  esac
done < <(find "$THEME" -name 'product_logo*.png' -print0)

cp "$LOGO" "$THEME/crux_origin/product_logo.svg"
cp "$LOGO" "$THEME/crux_origin/product_logo_animation.svg"
echo "Rendered $(find "$THEME" -name 'product_logo*.png' | wc -l) logos."

#!/usr/bin/env bash
# Crux Browser launcher.
# Per-user flags can be placed (one per line) in:
#   ~/.config/crux-browser-flags.conf
# Lines starting with '#' are ignored.
#
# This file is equivalent to a persistent browser command line: anyone who
# can write it controls the switches of every future launch. Switches that
# dismantle the sandbox/web-security boundary or open a debugging port are
# therefore rejected unless the flags file is private to the user
# (mode 600 or stricter), which is the explicit opt-in for dangerous flags.
set -euo pipefail

# Register chooser entries for this user; never change existing defaults.
if [[ -f /opt/crux-browser/crux-browser-register-desktop.py && "${1:-}" != --version && "${1:-}" != --help ]]; then
  python3 /opt/crux-browser/crux-browser-register-desktop.py 2>/dev/null || true
fi


XDG_CONFIG_HOME="${XDG_CONFIG_HOME:-$HOME/.config}"
FLAGS=()
FLAGS_FILE="$XDG_CONFIG_HOME/crux-browser-flags.conf"

is_dangerous_flag() {
  case "$1" in
    --no-sandbox|--no-zygote|--disable-web-security|--ignore-certificate-errors|\
    --allow-insecure-localhost|--disable-site-isolation-trials|\
    --remote-debugging-port|--remote-debugging-port=*|\
    --remote-debugging-address|--remote-debugging-address=*|\
    --remote-debugging-pipe)
      return 0
      ;;
    *)
      return 1
      ;;
  esac
}

if [[ -f "$FLAGS_FILE" ]]; then
  flags_file_private=false
  # stat failure (odd platform) falls back to treating the file as shared.
  perms="$(stat -c '%a' "$FLAGS_FILE" 2>/dev/null || echo 644)"
  if [[ "$perms" =~ ^[0-7]*00$ ]]; then
    flags_file_private=true
  fi
  while IFS= read -r line || [[ -n "$line" ]]; do
    # Trim surrounding whitespace (spaces, tabs, CR) and skip blanks/comments.
    line="${line//$'\r'/}"
    line="${line#"${line%%[![:space:]]*}"}"
    line="${line%"${line##*[![:space:]]}"}"
    [[ -z "$line" ]] && continue
    [[ "$line" == \#* ]] && continue
    if is_dangerous_flag "$line" && [[ "$flags_file_private" != true ]]; then
      echo "crux-browser: refusing dangerous flag '$line' from $FLAGS_FILE (chmod 600 the file to opt in)" >&2
      continue
    fi
    FLAGS+=("$line")
  done < "$FLAGS_FILE"
fi

exec /opt/crux-browser/crux "${FLAGS[@]}" "$@"

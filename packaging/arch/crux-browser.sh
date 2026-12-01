#!/usr/bin/env bash
# Crux Browser launcher.
# Per-user flags can be placed (one per line) in:
#   ~/.config/crux-browser-flags.conf
# Lines starting with '#' are ignored.
set -euo pipefail

XDG_CONFIG_HOME="${XDG_CONFIG_HOME:-$HOME/.config}"
FLAGS=()
FLAGS_FILE="$XDG_CONFIG_HOME/crux-browser-flags.conf"
if [[ -f "$FLAGS_FILE" ]]; then
  while IFS= read -r line || [[ -n "$line" ]]; do
    [[ "$line" =~ ^[[:space:]]*# ]] && continue
    [[ -z "${line// }" ]] && continue
    FLAGS+=("$line")
  done < "$FLAGS_FILE"
fi

exec /opt/crux-browser/crux "${FLAGS[@]}" "$@"

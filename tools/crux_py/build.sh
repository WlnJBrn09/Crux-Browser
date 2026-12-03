#!/usr/bin/env bash
# Builds the Rust Python-extension modules and installs them next to their
# former .py files (src/crux/script/), where Python importers find them via
# the usual PYTHONPATH setup. Re-run after changing any crate in this dir.
#
# Pass --check to verify that the installed script/*.abi3.so binaries exist,
# that tools/crux_py/src.sha256 matches the current Rust sources, and that
# tools/crux_py/bin.sha256 matches the committed .abi3.so binaries byte for
# byte (so a tampered .so cannot pass by leaving the sources untouched).
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
modules=(crux_app_bundle_utils crux_chromium_utils crux_license_helper crux_version_utils)
stamp="$here/src.sha256"
binstamp="$here/bin.sha256"

compute_manifest() {
  (
    cd "$here"
    LC_ALL=C find Cargo.toml Cargo.lock \
      crux_app_bundle_utils crux_chromium_utils crux_license_helper crux_version_utils \
      -type f \( -name 'Cargo.toml' -o -name 'Cargo.lock' -o -name '*.rs' \) \
      | LC_ALL=C sort \
      | xargs sha256sum
  )
}

compute_bin_manifest() {
  (
    cd "$here/../../script"
    sha256sum "${modules[@]/%/.abi3.so}"
  )
}

if [[ "${1:-}" == "--check" ]]; then
  for name in "${modules[@]}"; do
    so="$here/../../script/${name}.abi3.so"
    if [[ ! -f "$so" ]]; then
      echo "error: missing $so (run tools/crux_py/build.sh)" >&2
      exit 1
    fi
  done
  if [[ ! -f "$stamp" ]]; then
    echo "error: missing $stamp (run tools/crux_py/build.sh)" >&2
    exit 1
  fi
  if ! diff -u "$stamp" <(compute_manifest); then
    echo "error: tools/crux_py Rust sources changed since script/*.abi3.so were built; run tools/crux_py/build.sh" >&2
    exit 1
  fi
  if [[ ! -f "$binstamp" ]]; then
    echo "error: missing $binstamp (run tools/crux_py/build.sh)" >&2
    exit 1
  fi
  if ! diff -u "$binstamp" <(compute_bin_manifest); then
    echo "error: script/*.abi3.so do not match tools/crux_py/bin.sha256; run tools/crux_py/build.sh" >&2
    exit 1
  fi
  echo "crux_py binaries are up to date."
  exit 0
fi

cargo build --release --quiet --manifest-path "$here/Cargo.toml"
for name in "${modules[@]}"; do
  cp "$here/target/release/lib${name}.so" "$here/../../script/${name}.abi3.so"
  echo "installed script/${name}.abi3.so"
done
compute_manifest > "$stamp"
compute_bin_manifest > "$binstamp"
echo "updated tools/crux_py/src.sha256 and bin.sha256"

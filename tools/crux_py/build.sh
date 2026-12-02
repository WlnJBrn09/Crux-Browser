#!/usr/bin/env bash
# Builds the Rust Python-extension modules and installs them next to their
# former .py files (src/crux/script/), where Python importers find them via
# the usual PYTHONPATH setup. Re-run after changing any crate in this dir.
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cargo build --release --quiet --manifest-path "$here/Cargo.toml"
for name in crux_app_bundle_utils crux_chromium_utils crux_license_helper crux_version_utils; do
  cp "$here/target/release/lib${name}.so" "$here/../../script/${name}.abi3.so"
  echo "installed script/${name}.abi3.so"
done

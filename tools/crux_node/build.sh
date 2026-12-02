#!/usr/bin/env bash
# Builds the Rust N-API addon and installs it next to the build-command lib
# loaders that import it. Re-run after changing the crate in this dir.
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cargo build --release --quiet --manifest-path "$here/Cargo.toml"
cp "$here/target/release/libcrux_build_native.so" \
  "$here/../../build/commands/lib/crux_build_native.node"
echo "installed build/commands/lib/crux_build_native.node"

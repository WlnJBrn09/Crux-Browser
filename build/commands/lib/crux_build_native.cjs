// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// CommonJS shim so both Node ESM and Jest (CJS transform) can load the
// Rust addon built by tools/crux_node/build.sh.
// @ts-expect-error: native addon has no type declarations; the .ts loaders
// type its surface at their import sites.
module.exports = require('./crux_build_native.node')

// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Implementation lives in Rust (tools/crux_node); this loader re-exports it.
import native from './crux_build_native.cjs'

export default native.calculateFileChecksum

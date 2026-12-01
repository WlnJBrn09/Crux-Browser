// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Aggregates the generated crux wallet mojom modules into a single module, so
// that consumers can `import * as CruxWallet from '.../crux_wallet'` without
// having to know which mojom file a definition lives in.
export * from 'gen/crux/components/crux_wallet/common/crux_wallet.mojom.m.js'
export * from 'gen/crux/components/crux_wallet/common/meld_integration.mojom.m.js'
export * from 'gen/crux/components/crux_wallet/common/mojom/crux_wallet_common.mojom.m.js'

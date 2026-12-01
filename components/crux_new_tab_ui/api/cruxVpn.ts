// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as CruxVPN from 'gen/crux/components/crux_vpn/common/mojom/crux_vpn.mojom.m.js'
// Provide access to all the generated types
export * from 'gen/crux/components/crux_vpn/common/mojom/crux_vpn.mojom.m.js'

export default function getVPNServiceHandler () {
  return CruxVPN.ServiceHandler.getRemote()
}

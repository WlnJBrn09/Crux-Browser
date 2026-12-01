// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxVPNState } from '../../../reducers/crux_vpn'
import * as CruxVPN from '../../../api/cruxVpn'

export default function getCruxVPNState (): CruxVPNState {
  return {
    purchasedState: CruxVPN.PurchasedState.NOT_PURCHASED,
    connectionState: CruxVPN.ConnectionState.DISCONNECTED,
    selectedRegion: new CruxVPN.Region()
  }
}

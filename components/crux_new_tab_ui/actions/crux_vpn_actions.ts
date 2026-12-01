// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { createAction } from 'redux-act'
import * as CruxVPN from '../api/cruxVpn'

export const initialize = createAction<CruxVPN.PurchasedState>('initialize')
export const toggleConnection = createAction('toggleConnection')
export const launchVPNPanel = createAction('launchVPNPanel')
export const openVPNAccountPage =
  createAction<CruxVPN.ManageURLType>('openVPNAccountPage')
export const purchasedStateChanged = createAction<CruxVPN.PurchasedState>(
  'purchasedStateChanged'
)
export const connectionStateChanged = createAction<CruxVPN.ConnectionState>(
  'connectionStateChanged'
)
export const selectedRegionChanged = createAction<CruxVPN.Region>(
  'connectionStateChanged'
)

// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { createReducer } from 'redux-act'
import * as Actions from '../../actions/crux_vpn_actions'
import * as CruxVPN from '../../api/cruxVpn'

// Set true to initialzied when final purchased state is received once.
// Before that, vpn card is not rendered.
export type CruxVPNState = {
  purchasedState: CruxVPN.PurchasedState
  connectionState: CruxVPN.ConnectionState
  selectedRegion: CruxVPN.Region
}

const defaultState: CruxVPNState = {
  purchasedState: CruxVPN.PurchasedState.NOT_PURCHASED,
  connectionState: CruxVPN.ConnectionState.DISCONNECTED,
  selectedRegion: new CruxVPN.Region()
}

const reducer = createReducer<CruxVPNState>({}, defaultState)

reducer.on(Actions.connectionStateChanged, (state, payload): CruxVPNState => {
  return {
    ...state,
    connectionState: payload
  }
})

reducer.on(Actions.purchasedStateChanged, (state, payload): CruxVPNState => {
  // Don't update if it's in-progress to prevent unnecessary vpn card page chanage.
  const isLoading = payload === CruxVPN.PurchasedState.LOADING

  return {
    ...state,
    purchasedState:
      isLoading
        ? state.purchasedState
        : payload
  }
})

reducer.on(Actions.selectedRegionChanged, (state, payload): CruxVPNState => {
  return {
    ...state,
    selectedRegion: payload
  }
})

export default reducer

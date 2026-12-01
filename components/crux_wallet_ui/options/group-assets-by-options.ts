// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { DropdownFilterOption } from '../constants/types'

export const NoneGroupByOption: DropdownFilterOption = {
  id: 'none',
  name: S.CRUX_WALLET_NONE,
}

export const AccountsGroupByOption: DropdownFilterOption = {
  id: 'accounts',
  name: S.CRUX_WALLET_ACCOUNTS,
}

export const NetworksGroupByOption: DropdownFilterOption = {
  id: 'networks',
  name: S.CRUX_WALLET_NETWORKS,
}

export const GroupAssetsByOptions: DropdownFilterOption[] = [
  NoneGroupByOption,
  AccountsGroupByOption,
  NetworksGroupByOption,
]

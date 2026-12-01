// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Types
import { CruxWallet, DAppPermissionDurationOption } from '../constants/types'

export const DAppPermissionDurationOptions: DAppPermissionDurationOption[] = [
  {
    name: S.CRUX_WALLET_PERMISSION_UNTIL_CLOSE,
    id: CruxWallet.PermissionLifetimeOption.kPageClosed,
  },
  {
    name: S.CRUX_WALLET_PERMISSION_ONE_DAY,
    id: CruxWallet.PermissionLifetimeOption.k24Hours,
  },
  {
    name: S.CRUX_WALLET_PERMISSION_ONE_WEEK,
    id: CruxWallet.PermissionLifetimeOption.k7Days,
  },
  {
    name: S.CRUX_WALLET_PERMISSION_FOREVER,
    id: CruxWallet.PermissionLifetimeOption.kForever,
  },
]

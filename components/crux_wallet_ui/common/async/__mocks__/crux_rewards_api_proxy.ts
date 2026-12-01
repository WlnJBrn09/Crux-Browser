// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxRewardsProxyOverrides } from '../../../constants/testing_types'
import type { CruxRewardsProxyInstance } from '../crux_rewards_api_proxy'

export class MockCruxRewardsProxy {
  overrides: CruxRewardsProxyOverrides = {
    rewardsEnabled: true,
    balance: 100.5,
    externalWallet: null,
    isRewardsCardVerified: false,
  }

  applyOverrides = (overrides?: CruxRewardsProxyOverrides) => {
    if (!overrides) {
      return
    }

    this.overrides = { ...this.overrides, ...overrides }
  }

  getRewardsEnabled = async () => {
    return this.overrides.rewardsEnabled
  }

  fetchBalance = async () => {
    return this.overrides.balance
  }

  getExternalWallet = async () => {
    return this.overrides.externalWallet
  }

  getIsRewardsCardVerified = async () => {
    return this.overrides.isRewardsCardVerified ?? false
  }
}

export type MockCruxRewardsProxyInstance = InstanceType<
  typeof MockCruxRewardsProxy
>

let cruxRewardsProxyInstance: MockCruxRewardsProxyInstance

export const getCruxRewardsProxy = () => {
  if (!cruxRewardsProxyInstance) {
    cruxRewardsProxyInstance = new MockCruxRewardsProxy()
  }

  return cruxRewardsProxyInstance as unknown as CruxRewardsProxyInstance
    & MockCruxRewardsProxy
}

export function resetRewardsProxy(
  overrides?: CruxRewardsProxyOverrides | undefined,
) {
  cruxRewardsProxyInstance = new MockCruxRewardsProxy()
  cruxRewardsProxyInstance.applyOverrides(overrides)
}

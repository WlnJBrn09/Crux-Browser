/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_POLICY_HANDLERS_CRUX_ADBLOCK_POLICY_HANDLER_H_
#define CRUX_BROWSER_POLICY_HANDLERS_CRUX_ADBLOCK_POLICY_HANDLER_H_

#include "components/policy/core/browser/configuration_policy_handler.h"

class PrefValueMap;

namespace policy {

class PolicyMap;

// Values for the DefaultCruxAdblockSetting policy. These must be in sync
// with the policy definition DefaultCruxAdblockSetting.yaml.
enum class CruxAdblockSetting {
  kAllowAds = 1,
  kBlockAds = 2,
};

// Handles the |policy::key::kDefaultCruxAdblockSetting| policy.
class CruxAdblockPolicyHandler : public IntRangePolicyHandlerBase {
 public:
  CruxAdblockPolicyHandler();
  ~CruxAdblockPolicyHandler() override;

  CruxAdblockPolicyHandler(const CruxAdblockPolicyHandler&) = delete;
  CruxAdblockPolicyHandler& operator=(const CruxAdblockPolicyHandler&) =
      delete;

 protected:
  // IntRangePolicyHandlerBase:
  void ApplyPolicySettings(const PolicyMap& policies,
                           PrefValueMap* prefs) override;
};

}  // namespace policy

#endif  // CRUX_BROWSER_POLICY_HANDLERS_CRUX_ADBLOCK_POLICY_HANDLER_H_

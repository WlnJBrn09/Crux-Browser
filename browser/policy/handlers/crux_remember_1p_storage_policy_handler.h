/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_POLICY_HANDLERS_CRUX_REMEMBER_1P_STORAGE_POLICY_HANDLER_H_
#define CRUX_BROWSER_POLICY_HANDLERS_CRUX_REMEMBER_1P_STORAGE_POLICY_HANDLER_H_

#include "components/policy/core/browser/configuration_policy_handler.h"

class PrefValueMap;

namespace policy {

class PolicyMap;

// Values for the DefaultCruxRemember1PStorageSetting policy. These must be in
// sync with the policy definition DefaultCruxRemember1PStorageSetting.yaml.
enum class CruxRemember1PStorageSetting {
  kRememberFirstPartyStorage = 1,
  kForgetFirstPartyStorage = 2,
};

// Handles the |policy::key::kDefaultCruxRemember1PStorageSetting| policy.
class CruxRemember1PStoragePolicyHandler : public IntRangePolicyHandlerBase {
 public:
  CruxRemember1PStoragePolicyHandler();
  ~CruxRemember1PStoragePolicyHandler() override;

  CruxRemember1PStoragePolicyHandler(
      const CruxRemember1PStoragePolicyHandler&) = delete;
  CruxRemember1PStoragePolicyHandler& operator=(
      const CruxRemember1PStoragePolicyHandler&) = delete;

 protected:
  // IntRangePolicyHandlerBase:
  void ApplyPolicySettings(const PolicyMap& policies,
                           PrefValueMap* prefs) override;
};

}  // namespace policy

#endif  // CRUX_BROWSER_POLICY_HANDLERS_CRUX_REMEMBER_1P_STORAGE_POLICY_HANDLER_H_

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_POLICY_HANDLERS_CRUX_FINGERPRINTING_V2_POLICY_HANDLER_H_
#define CRUX_BROWSER_POLICY_HANDLERS_CRUX_FINGERPRINTING_V2_POLICY_HANDLER_H_

#include "components/policy/core/browser/configuration_policy_handler.h"

namespace policy {

// Values for the DefaultCruxFingerprintingV2Setting policy. These must be in
// sync with the policy definition DefaultCruxFingerprintingV2Setting.yaml.
// Value 2 is deprecated Strict Fingerprinting mode and will be ignored if set.
enum class CruxFingerprintingV2Setting {
  kDisableFingerprintingProtection = 1,
  kEnableFingerprintingProtectionStandardMode = 3,
};

// Handles the |policy::key::kDefaultCruxFingerprintingV2Setting| policy.
class CruxFingerprintingV2PolicyHandler : public IntRangePolicyHandlerBase {
 public:
  CruxFingerprintingV2PolicyHandler();
  ~CruxFingerprintingV2PolicyHandler() override;

  CruxFingerprintingV2PolicyHandler(
      const CruxFingerprintingV2PolicyHandler&) = delete;
  CruxFingerprintingV2PolicyHandler& operator=(
      const CruxFingerprintingV2PolicyHandler&) = delete;

 protected:
  // IntRangePolicyHandlerBase:
  void ApplyPolicySettings(const PolicyMap& policies,
                           PrefValueMap* prefs) override;
};

}  // namespace policy

#endif  // CRUX_BROWSER_POLICY_HANDLERS_CRUX_FINGERPRINTING_V2_POLICY_HANDLER_H_

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/policy/handlers/crux_fingerprinting_v2_policy_handler.h"

#include "base/values.h"
#include "crux/components/constants/pref_names.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/policy/core/browser/configuration_policy_handler.h"
#include "components/policy/core/browser/configuration_policy_handler_parameters.h"
#include "components/policy/core/common/policy_map.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_value_map.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace policy {

class CruxFingerprintingV2PolicyHandlerTest : public testing::Test {
 protected:
  void SetAndApplyPolicy(base::Value value) {
    policies_.Set(key::kDefaultCruxFingerprintingV2Setting,
                  POLICY_LEVEL_MANDATORY, POLICY_SCOPE_USER,
                  POLICY_SOURCE_PLATFORM, std::move(value), nullptr);
    PolicyHandlerParameters params;
    handler_.ApplyPolicySettingsWithParameters(policies_, params, &prefs_);
  }

  PrefValueMap& prefs() { return prefs_; }

 private:
  PolicyMap policies_;
  PrefValueMap prefs_;
  CruxFingerprintingV2PolicyHandler handler_;
};

TEST_F(CruxFingerprintingV2PolicyHandlerTest, ApplyPolicyWithWrongTypeValue) {
  SetAndApplyPolicy(base::Value(false));

  base::Value* result;
  EXPECT_FALSE(prefs().GetValue(kManagedDefaultCruxFingerprintingV2, &result));
}

TEST_F(CruxFingerprintingV2PolicyHandlerTest,
       ApplyPolicyWithLessThanMinValue) {
  const int out_of_range_value =
      static_cast<int>(
          CruxFingerprintingV2Setting::kDisableFingerprintingProtection) -
      1;
  SetAndApplyPolicy(base::Value(out_of_range_value));

  base::Value* result;
  EXPECT_FALSE(prefs().GetValue(kManagedDefaultCruxFingerprintingV2, &result));
}

TEST_F(CruxFingerprintingV2PolicyHandlerTest,
       ApplyPolicyWithGreaterThanMaxValue) {
  const int out_of_range_value =
      static_cast<int>(CruxFingerprintingV2Setting::
                           kEnableFingerprintingProtectionStandardMode) +
      1;
  SetAndApplyPolicy(base::Value(out_of_range_value));

  base::Value* result;
  EXPECT_FALSE(prefs().GetValue(kManagedDefaultCruxFingerprintingV2, &result));
}

TEST_F(CruxFingerprintingV2PolicyHandlerTest,
       ApplyPolicyWithDeprecatedStrictFingerprintingModeValue) {
  // 2 is the deprecated value for the Strict Fingerprinting mode so it not
  // applied.
  const int deprecated_strict_mode = 2;
  SetAndApplyPolicy(base::Value(deprecated_strict_mode));

  base::Value* result;
  EXPECT_FALSE(prefs().GetValue(kManagedDefaultCruxFingerprintingV2, &result));
}

TEST_F(CruxFingerprintingV2PolicyHandlerTest,
       ApplyPolicyWithDisableFingerprintingValue) {
  const int valid_value = static_cast<int>(
      CruxFingerprintingV2Setting::kDisableFingerprintingProtection);
  SetAndApplyPolicy(base::Value(valid_value));

  int result;
  EXPECT_TRUE(
      prefs().GetInteger(kManagedDefaultCruxFingerprintingV2, &result));
  EXPECT_THAT(result, testing::Eq(CONTENT_SETTING_ALLOW));
}

TEST_F(CruxFingerprintingV2PolicyHandlerTest,
       ApplyPolicyWithFingerprintingStandardModeValue) {
  const int valid_value =
      static_cast<int>(CruxFingerprintingV2Setting::
                           kEnableFingerprintingProtectionStandardMode);
  SetAndApplyPolicy(base::Value(valid_value));

  int result;
  EXPECT_TRUE(
      prefs().GetInteger(kManagedDefaultCruxFingerprintingV2, &result));
  EXPECT_THAT(result, testing::Eq(CONTENT_SETTING_ASK));
}

}  // namespace policy

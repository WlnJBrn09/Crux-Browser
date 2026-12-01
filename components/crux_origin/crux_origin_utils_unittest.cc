/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_utils.h"

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_origin/features.h"
#include "crux/components/crux_origin/pref_names.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_origin {

// Test constants
constexpr char kTestGlobalPolicy[] = "TestGlobalPolicy";
constexpr char kTestProfilePolicy[] = "TestProfilePolicy";

class CruxOriginUtilsTest : public testing::Test {
 public:
  CruxOriginUtilsTest() = default;
  ~CruxOriginUtilsTest() override = default;

  void TearDown() override {
    auto* manager = CruxOriginPolicyManager::GetInstance();
    if (manager->IsInitialized()) {
      manager->Shutdown();
    }
  }

 protected:
  base::test::ScopedFeatureList scoped_feature_list_;
  TestingPrefServiceSimple pref_service_;
};

TEST_F(CruxOriginUtilsTest, IsCruxOriginPurchased_FeatureDisabled) {
  scoped_feature_list_.InitAndDisableFeature(features::kCruxOrigin);

  EXPECT_FALSE(IsCruxOriginPurchased());
}

TEST_F(CruxOriginUtilsTest,
       IsCruxOriginPurchased_FeatureEnabled_NotPurchased) {
  scoped_feature_list_.InitAndEnableFeature(features::kCruxOrigin);

  pref_service_.registry()->RegisterDictionaryPref(kCruxOriginPolicies);
  pref_service_.registry()->RegisterBooleanPref(kOriginPurchaseValidated,
                                                false);
  auto* manager = CruxOriginPolicyManager::GetInstance();
  manager->Init(CruxOriginPolicyMap(), CruxOriginPolicyMap(), &pref_service_);

  // Feature enabled but not purchased should return false
  EXPECT_FALSE(IsCruxOriginPurchased());
}

TEST_F(CruxOriginUtilsTest, IsCruxOriginPurchased_FeatureEnabled_Purchased) {
  scoped_feature_list_.InitAndEnableFeature(features::kCruxOrigin);

  pref_service_.registry()->RegisterDictionaryPref(kCruxOriginPolicies);
  pref_service_.registry()->RegisterBooleanPref(kOriginPurchaseValidated,
                                                false);
  auto* manager = CruxOriginPolicyManager::GetInstance();
  manager->Init(CruxOriginPolicyMap(), CruxOriginPolicyMap(), &pref_service_);
  manager->SetPurchased(true);

  // Feature enabled and purchased should return true
  EXPECT_TRUE(IsCruxOriginPurchased());
}

TEST_F(CruxOriginUtilsTest, GetCruxOriginPrefKey_BrowserPolicy) {
  std::string result = GetCruxOriginPrefKey(kTestGlobalPolicy, std::nullopt);

  EXPECT_EQ(kTestGlobalPolicy, result);
}

TEST_F(CruxOriginUtilsTest, GetCruxOriginPrefKey_ProfilePolicy) {
  std::string result = GetCruxOriginPrefKey(kTestProfilePolicy, "profile123");

  EXPECT_EQ("profile123.TestProfilePolicy", result);
}

TEST_F(CruxOriginUtilsTest, GetCruxOriginPrefKey_SpecialCharacters) {
  std::string result =
      GetCruxOriginPrefKey("Test-Policy_Key", "Profile-1_test");

  EXPECT_EQ("Profile-1_test.Test-Policy_Key", result);
}

}  // namespace crux_origin

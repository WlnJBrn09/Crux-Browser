// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_news/common/pref_names.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_news {

class CruxNewsPolicyTest : public testing::Test {
 public:
  CruxNewsPolicyTest() {
    prefs::RegisterProfilePrefs(pref_service_.registry());
  }

 protected:
  void BlockCruxNewsByPolicy(bool value) {
    pref_service_.SetManagedPref(prefs::kCruxNewsDisabledByPolicy,
                                 base::Value(value));
  }

  sync_preferences::TestingPrefServiceSyncable pref_service_;
};

TEST_F(CruxNewsPolicyTest, PolicyDisablesCruxNews) {
  // Initially, policy should not be disabled
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_FALSE(
      pref_service_.IsManagedPreference(prefs::kCruxNewsDisabledByPolicy));

  // Set policy to disable Crux News
  BlockCruxNewsByPolicy(true);

  // Test that the policy preference is set correctly
  EXPECT_TRUE(pref_service_.FindPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsDisabledByPolicy));

  // Test that IsEnabled returns false when policy disables it
  EXPECT_FALSE(IsEnabled(&pref_service_));
}

TEST_F(CruxNewsPolicyTest, PolicyEnablesCruxNews) {
  // Set policy to enable Crux News (policy value false = not disabled)
  BlockCruxNewsByPolicy(false);

  // Test that the policy preference is set correctly
  EXPECT_TRUE(pref_service_.FindPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsDisabledByPolicy));

  // Set user preferences needed for IsEnabled to return true
  pref_service_.SetBoolean(prefs::kNewTabPageShowToday, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);

  // Test that IsEnabled returns true when policy allows it and user opts in
  EXPECT_TRUE(IsEnabled(&pref_service_));
}

TEST_F(CruxNewsPolicyTest, NoPolicyDefaultBehavior) {
  // Test that the policy preference exists but is not managed by default
  EXPECT_TRUE(pref_service_.FindPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_FALSE(
      pref_service_.IsManagedPreference(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsDisabledByPolicy));

  // Set user preferences needed for IsEnabled to return true
  pref_service_.SetBoolean(prefs::kNewTabPageShowToday, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);

  // Test that IsEnabled returns true when no policy is set and user opts in
  EXPECT_TRUE(IsEnabled(&pref_service_));
}

TEST_F(CruxNewsPolicyTest, PolicyOverridesUserPreferences) {
  // Set user preferences to enable Crux News
  pref_service_.SetBoolean(prefs::kNewTabPageShowToday, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);

  // Without policy, should be enabled
  EXPECT_TRUE(IsEnabled(&pref_service_));

  // Set policy to disable Crux News
  BlockCruxNewsByPolicy(true);

  // Test that policy overrides user preferences
  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsDisabledByPolicy));
  EXPECT_FALSE(IsEnabled(&pref_service_));
}

}  // namespace crux_news

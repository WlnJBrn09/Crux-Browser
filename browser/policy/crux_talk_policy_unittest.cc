// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_talk/pref_names.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gtest/include/gtest/gtest.h"

class CruxTalkPolicyTest : public testing::Test {
 public:
  CruxTalkPolicyTest() {
    // Register the Crux Talk policy preference
    pref_service_.registry()->RegisterBooleanPref(
        crux_talk::prefs::kDisabledByPolicy, false);
  }

 protected:
  void SetCruxTalkDisabledByPolicy(bool value) {
    pref_service_.SetManagedPref(crux_talk::prefs::kDisabledByPolicy,
                                 base::Value(value));
  }

  sync_preferences::TestingPrefServiceSyncable pref_service_;
};

TEST_F(CruxTalkPolicyTest, PolicyDisablesCruxTalk) {
  // Initially, policy should not be disabled
  EXPECT_FALSE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_FALSE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));

  // Set policy to disable Crux Talk
  SetCruxTalkDisabledByPolicy(true);

  // Test that the policy preference is set correctly
  EXPECT_TRUE(
      pref_service_.FindPreference(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_TRUE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
}

TEST_F(CruxTalkPolicyTest, PolicyEnablesCruxTalk) {
  // Set policy to explicitly enable Crux Talk
  SetCruxTalkDisabledByPolicy(false);

  // Test that the policy preference is set correctly
  EXPECT_TRUE(
      pref_service_.FindPreference(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_FALSE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
}

TEST_F(CruxTalkPolicyTest, PolicyChangesAreReflected) {
  // Start with policy disabled
  SetCruxTalkDisabledByPolicy(false);
  EXPECT_FALSE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));

  // Change policy to enabled
  SetCruxTalkDisabledByPolicy(true);
  EXPECT_TRUE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_TRUE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));
}

TEST_F(CruxTalkPolicyTest, DefaultValueWhenNotManaged) {
  // When not managed by policy, should be false by default
  EXPECT_FALSE(pref_service_.GetBoolean(crux_talk::prefs::kDisabledByPolicy));
  EXPECT_FALSE(
      pref_service_.IsManagedPreference(crux_talk::prefs::kDisabledByPolicy));
}

/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/ads_util.h"

#include "base/test/scoped_command_line.h"
#include "crux/components/crux_ads/core/internal/common/locale/test/fake_locale.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_rewards/core/rewards_flags.h"
#include "build/build_config.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsAdsUtilTest : public ::testing::Test {
  void SetUp() override {
    prefs_.registry()->RegisterBooleanPref(
        crux_rewards::prefs::kUseRewardsStagingServer, false);

    crux_rewards::RewardsFlags::SetForceParsingForTesting(true);
  }

  void TearDown() override {
    crux_rewards::RewardsFlags::SetForceParsingForTesting(false);
  }

 protected:
  test::FakeLocale fake_locale_;

  TestingPrefServiceSimple prefs_;

  base::test::ScopedCommandLine scoped_command_line_;
};

TEST_F(CruxAdsAdsUtilTest, UsesDefaultEnvironment) {
#if defined(OFFICIAL_BUILD)
  // In official builds, the default is production.
  EXPECT_FALSE(IsStagingEnvironment(prefs_));
#else
  // In non-official builds, the default is staging.
  EXPECT_TRUE(IsStagingEnvironment(prefs_));
#endif  // OFFICIAL_BUILD
}

TEST_F(CruxAdsAdsUtilTest, UsesStagingEnvironmentWhenEnabledFromCommandLine) {
  scoped_command_line_.GetProcessCommandLine()->AppendSwitchASCII(
      "rewards", "staging=true");
  EXPECT_TRUE(IsStagingEnvironment(prefs_));
}

TEST_F(CruxAdsAdsUtilTest, UsesProductionWhenDisabledFromCommandLine) {
  scoped_command_line_.GetProcessCommandLine()->AppendSwitchASCII(
      "rewards", "staging=false");
  EXPECT_FALSE(IsStagingEnvironment(prefs_));
}

#if BUILDFLAG(IS_ANDROID)
TEST_F(CruxAdsAdsUtilTest, UsesStagingWhenEnabledOnAndroid) {
  scoped_command_line_.GetProcessCommandLine()->AppendSwitchASCII(
      "rewards", "staging=false");
  prefs_.SetBoolean(crux_rewards::prefs::kUseRewardsStagingServer, true);
  EXPECT_TRUE(IsStagingEnvironment(prefs_));
}
#endif

TEST_F(CruxAdsAdsUtilTest, IsSupportedRegion) {
  // Arrange
  fake_locale_.SetCountryCode("US");

  // Act & Assert
  EXPECT_TRUE(IsSupportedRegion());
}

TEST_F(CruxAdsAdsUtilTest, IsUnsupportedRegion) {
  // Arrange
  fake_locale_.SetCountryCode(/*cuba*/ "CU");

  // Act & Assert
  EXPECT_FALSE(IsSupportedRegion());
}

}  // namespace crux_ads

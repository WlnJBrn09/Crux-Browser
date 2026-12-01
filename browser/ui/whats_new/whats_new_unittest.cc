/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/memory/raw_ptr.h"
#include "base/metrics/field_trial.h"
#include "base/metrics/field_trial_param_associator.h"
#include "crux/browser/ui/whats_new/pref_names.h"
#include "crux/browser/ui/whats_new/whats_new_util.h"
#include "crux/components/l10n/common/test/scoped_default_locale.h"
#include "chrome/browser/profiles/chrome_version_service.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile_manager.h"
#include "components/prefs/testing_pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace whats_new {

namespace {

constexpr char kWhatsNewTrial[] = "WhatsNewStudy";

}  // namespace

class CruxWhatsNewTest : public testing::Test {
 public:
  CruxWhatsNewTest()
      : testing_profile_manager_(TestingBrowserProcess::GetGlobal()) {}
  ~CruxWhatsNewTest() override = default;

  void SetUp() override {
    RegisterLocalStatePrefs(local_state_.registry());
    PrepareValidFieldTrialParams();
    ASSERT_TRUE(testing_profile_manager_.SetUp());
    profile_ = testing_profile_manager_.CreateTestingProfile("testing_profile");
    testing_profile_manager_.SetProfileAsLastUsed(profile_);

    // Make updated user.
    ChromeVersionService::SetVersion(profile_->GetPrefs(), "112.1.50.4");
  }

  void TearDown() override {
    // Clear the file-static version override set by tests.
    SetCurrentVersionForTesting(0);
  }

  void PrepareValidFieldTrialParams() {
    std::map<std::string, std::string> params;
    params[GetTargetMajorVersionParamName()] = "1.51";
    ASSERT_TRUE(
        base::AssociateFieldTrialParams(kWhatsNewTrial, "Enabled", params));
  }

  content::BrowserTaskEnvironment task_environment_;
  TestingPrefServiceSimple local_state_;
  TestingProfileManager testing_profile_manager_;
  raw_ptr<TestingProfile> profile_ = nullptr;
};

TEST_F(CruxWhatsNewTest, SupportedLangTest) {
  // Prepare all other factors to show crux whats-new except lang.
  // Set current version with field trial's target major version(1.51)
  SetCurrentVersionForTesting(1.51);
  base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled");

  // Italy is not supported yet.
  {
    const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("it_IT");
    EXPECT_FALSE(ShouldShowCruxWhatsNewForState(&local_state_));
  }

  // South korea is supported.
  {
    const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("ko_KR");
    EXPECT_TRUE(ShouldShowCruxWhatsNewForState(&local_state_));
  }
}

// Test when field trial is not available.
// base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled") is not
// called.
TEST_F(CruxWhatsNewTest, FieldTrialNotAvailableTest) {
  // Set supported lang.
  const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("en_US");

  // Set current version with field trial's target major version(1.51)
  SetCurrentVersionForTesting(1.51);

  EXPECT_FALSE(ShouldShowCruxWhatsNewForState(&local_state_));
}

// Test when profile created version and current version is same.
// We treat these users as users who have never experienced updates.
// For these users, we don't launch whats-new.
TEST_F(CruxWhatsNewTest, NotUpdatedUserTest) {
  // Make not updated user. Profile created version is 1.51 and
  // current version is set as 1.51 below.
  ChromeVersionService::SetVersion(profile_->GetPrefs(), "112.1.51.4");

  // Set supported lang.
  const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("en_US");

  // Set current version with field trial's target major version(1.51)
  SetCurrentVersionForTesting(1.51);
  base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled");

  EXPECT_EQ(0, local_state_.GetDouble(prefs::kWhatsNewLastVersion));
  EXPECT_FALSE(ShouldShowCruxWhatsNewForState(&local_state_));
  EXPECT_EQ(0, local_state_.GetDouble(prefs::kWhatsNewLastVersion));
}

// Test when current version and target version is matched.
TEST_F(CruxWhatsNewTest, MatchedCurrentVersionTest) {
  // Set supported lang.
  const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("en_US");

  // Set current version with field trial's target major version(1.51)
  SetCurrentVersionForTesting(1.51);
  base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled");

  EXPECT_NE(1.51, local_state_.GetDouble(prefs::kWhatsNewLastVersion));
  EXPECT_TRUE(ShouldShowCruxWhatsNewForState(&local_state_));
  EXPECT_EQ(1.51, local_state_.GetDouble(prefs::kWhatsNewLastVersion));
}

// Test when current version and target version is not matched.
TEST_F(CruxWhatsNewTest, NotMatchedCurrentVersionTest) {
  // Set supported lang.
  const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("en_US");

  // Set different version as current version. field trial's target major
  // version is 1.51
  SetCurrentVersionForTesting(1.52);
  base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled");

  EXPECT_FALSE(ShouldShowCruxWhatsNewForState(&local_state_));
}

// Test whats-new is already shown by setting 1.51 to prefs in advance.
TEST_F(CruxWhatsNewTest, NotWhatsNewIsAlreadyShown) {
  // Set supported lang.
  const crux_l10n::test::ScopedDefaultLocale scoped_default_locale("en_US");

  // Set different version as current version. field trial's target major
  // version is 1.51
  SetCurrentVersionForTesting(1.51);
  base::FieldTrialList::CreateFieldTrial(kWhatsNewTrial, "Enabled");

  local_state_.SetDouble(prefs::kWhatsNewLastVersion, 1.51);
  EXPECT_FALSE(ShouldShowCruxWhatsNewForState(&local_state_));
}

}  // namespace whats_new

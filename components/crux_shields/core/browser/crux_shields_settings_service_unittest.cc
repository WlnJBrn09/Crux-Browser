// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"

#include <array>
#include <tuple>

#include "base/test/scoped_feature_list.h"
#include "base/test/task_environment.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/crux_shields/core/browser/crux_shields_test_utils.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/query_filter/common/pref_names.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

using crux_shields::mojom::AdBlockMode;
using crux_shields::mojom::AutoShredMode;
using crux_shields::mojom::FingerprintMode;

class CruxShieldsSettingsServiceTest : public testing::Test {
 public:
  CruxShieldsSettingsServiceTest() {}
  ~CruxShieldsSettingsServiceTest() override = default;

  void SetUp() override {
    HostContentSettingsMap::RegisterProfilePrefs(profile_prefs_.registry());
    crux_shields::RegisterShieldsP3AProfilePrefs(profile_prefs_.registry());
    crux_shields::RegisterShieldsP3ALocalPrefs(local_state_.registry());
    profile_prefs_.registry()->RegisterBooleanPref(
        query_filter::kTrackingQueryParametersFilteringEnabled, true);
    host_content_settings_map_ = new HostContentSettingsMap(
        &profile_prefs_, false /* is_off_the_record */,
        false /* store_last_modified */, false /* restore_session */,
        false /* should_record_metrics */);
    crux_shields_settings_ =
        std::make_unique<crux_shields::CruxShieldsSettingsService>(
            *GetHostContentSettingsMap(), GetLocalState(), &profile_prefs_);
  }

  void TearDown() override { host_content_settings_map_->ShutdownOnUIThread(); }

  TestingPrefServiceSimple* GetLocalState() { return &local_state_; }
  sync_preferences::TestingPrefServiceSyncable* GetProfilePrefs() {
    return &profile_prefs_;
  }
  HostContentSettingsMap* GetHostContentSettingsMap() {
    return host_content_settings_map_.get();
  }

  const GURL kTestUrl{"https://brave.com"};

  crux_shields::CruxShieldsSettingsService* crux_shields_settings() {
    return crux_shields_settings_.get();
  }

  base::Value AutoShredDictFrom(AutoShredMode mode) {
    base::Value dict(base::Value::Type::DICT);
    dict.GetDict().Set(crux_shields::AutoShredSetting::kName,
                       static_cast<int>(mode));
    return dict;
  }

 private:
  // These tests are part of the "crux_components_unittests" target and the
  // test runner inherits from base::TestSuite rather than ChromeTestSuite.
  // The latter is the one that automatically adds this seed for tests.
  // See chrome_test_suite.h for the equivalent seed.
  crux_shields::ScopedStableFarblingTokensForTesting stable_farbling_seed_{
      1, base::Token()};
  base::test::TaskEnvironment task_environment_;
  TestingPrefServiceSimple local_state_;
  sync_preferences::TestingPrefServiceSyncable profile_prefs_;
  scoped_refptr<HostContentSettingsMap> host_content_settings_map_;
  std::unique_ptr<crux_shields::CruxShieldsSettingsService>
      crux_shields_settings_;
};

TEST_F(CruxShieldsSettingsServiceTest, CruxShieldsEnabled) {
  // verify the initial values
  EXPECT_TRUE(crux_shields_settings()->IsCruxShieldsEnabled(kTestUrl));
  EXPECT_TRUE(crux_shields::IsCruxShieldsEnabled(GetHostContentSettingsMap(),
                                                   kTestUrl));

  crux_shields_settings()->SetCruxShieldsEnabled(false, kTestUrl);
  EXPECT_FALSE(crux_shields_settings()->IsCruxShieldsEnabled(kTestUrl));
  // verify underlying value IsCruxShieldsEnabled is updated
  EXPECT_FALSE(crux_shields::IsCruxShieldsEnabled(GetHostContentSettingsMap(),
                                                    kTestUrl));

  // verify other urls unchanged
  EXPECT_TRUE(crux_shields_settings()->IsCruxShieldsEnabled(
      GURL("https://example.com")));
  EXPECT_TRUE(crux_shields::IsCruxShieldsEnabled(
      GetHostContentSettingsMap(), GURL("https://example.com")));
}

TEST_F(CruxShieldsSettingsServiceTest, IsQueryFilteringEnabled) {
  const GURL other_url("https://example.com");
  EXPECT_TRUE(crux_shields_settings()->IsQueryFilteringEnabled(kTestUrl));

  // Disabling Crux Shields for a site only affects that site.
  crux_shields_settings()->SetCruxShieldsEnabled(false, kTestUrl);
  EXPECT_FALSE(crux_shields_settings()->IsQueryFilteringEnabled(kTestUrl));
  EXPECT_TRUE(crux_shields_settings()->IsQueryFilteringEnabled(other_url));

  // Disabling the pref turns query filtering off for every site.
  GetProfilePrefs()->SetBoolean(
      query_filter::kTrackingQueryParametersFilteringEnabled, false);
  EXPECT_FALSE(crux_shields_settings()->IsQueryFilteringEnabled(other_url));
  GetProfilePrefs()->SetBoolean(
      query_filter::kTrackingQueryParametersFilteringEnabled, true);
  EXPECT_TRUE(crux_shields_settings()->IsQueryFilteringEnabled(other_url));
}

TEST_F(CruxShieldsSettingsServiceTest, IsCruxShieldsManaged) {
  const GURL host("http://host.com");

  // By default shields status should be non-managed as no override of the prefs
  // was added via policies.
  EXPECT_FALSE(crux_shields_settings()->IsCruxShieldsManaged(host));

  // Set up the corresponding managed pref which will take precedence over the
  // user prefs to simulate managed case. Check shields is correctly shown as
  // managed.
  base::ListValue disabled_list;
  disabled_list.Append("[*.]host.com");
  GetProfilePrefs()->SetManagedPref(kManagedCruxShieldsDisabledForUrls,
                                    std::move(disabled_list));
  EXPECT_TRUE(crux_shields_settings()->IsCruxShieldsManaged(host));
}

TEST_F(CruxShieldsSettingsServiceTest, AdBlockMode) {
  // verify the initial values
  EXPECT_EQ(crux_shields_settings()->GetAdBlockMode(kTestUrl),
            AdBlockMode::STANDARD);
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), kTestUrl),
      crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::BLOCK_THIRD_PARTY);

  crux_shields_settings()->SetAdBlockMode(AdBlockMode::AGGRESSIVE, kTestUrl);
  EXPECT_EQ(crux_shields_settings()->GetAdBlockMode(kTestUrl),
            AdBlockMode::AGGRESSIVE);
  // verify underlying AdControlType & CosmeticFilteringControlType is updated
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), kTestUrl),
      crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::BLOCK);

  crux_shields_settings()->SetAdBlockMode(AdBlockMode::ALLOW, kTestUrl);
  EXPECT_EQ(crux_shields_settings()->GetAdBlockMode(kTestUrl),
            AdBlockMode::ALLOW);
  // verify underlying AdControlType & CosmeticFilteringControlType is updated
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), kTestUrl),
      crux_shields::ControlType::ALLOW);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::ALLOW);

  // verify other urls remain unchanged
  EXPECT_EQ(
      crux_shields_settings()->GetAdBlockMode(GURL("https://example.com")),
      AdBlockMode::STANDARD);
}

TEST_F(CruxShieldsSettingsServiceTest, DefaultAdBlockMode) {
  // explicitly set so we can verify this is unchanged by updating default
  crux_shields_settings()->SetAdBlockMode(AdBlockMode::STANDARD, kTestUrl);

  // verify the initial default values
  EXPECT_EQ(crux_shields_settings()->GetDefaultAdBlockMode(),
            AdBlockMode::STANDARD);
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), GURL()),
      crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), GURL()),
            crux_shields::ControlType::BLOCK_THIRD_PARTY);

  crux_shields_settings()->SetDefaultAdBlockMode(AdBlockMode::AGGRESSIVE);
  EXPECT_EQ(crux_shields_settings()->GetDefaultAdBlockMode(),
            AdBlockMode::AGGRESSIVE);
  // verify underlying AdControlType & CosmeticFilteringControlType is updated
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), GURL()),
      crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), GURL()),
            crux_shields::ControlType::BLOCK);
  // verify defaults apply to all
  EXPECT_EQ(
      crux_shields_settings()->GetAdBlockMode(GURL("https://example.com")),
      AdBlockMode::AGGRESSIVE);
  // verify underlying AdControlType & CosmeticFilteringControlType is updated
  EXPECT_EQ(crux_shields::GetAdControlType(GetHostContentSettingsMap(),
                                            GURL("https://example.com")),
            crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), GURL("https://example.com")),
            crux_shields::ControlType::BLOCK);

  // verify explict set adblock mode is unchanged
  EXPECT_EQ(crux_shields_settings()->GetAdBlockMode(kTestUrl),
            AdBlockMode::STANDARD);
  // verify underlying AdControlType & CosmeticFilteringControlType is unchanged
  EXPECT_EQ(
      crux_shields::GetAdControlType(GetHostContentSettingsMap(), kTestUrl),
      crux_shields::ControlType::BLOCK);
  EXPECT_EQ(crux_shields::GetCosmeticFilteringControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::BLOCK_THIRD_PARTY);
}

TEST_F(CruxShieldsSettingsServiceTest, FingerprintMode) {
  // verify the initial values
  EXPECT_EQ(crux_shields_settings()->GetFingerprintMode(kTestUrl),
            FingerprintMode::STANDARD_MODE);
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::DEFAULT);

  crux_shields_settings()->SetFingerprintMode(FingerprintMode::ALLOW_MODE,
                                               kTestUrl);
  EXPECT_EQ(crux_shields_settings()->GetFingerprintMode(kTestUrl),
            FingerprintMode::ALLOW_MODE);
  // verify underlying FingerprintingControlType is updated
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::ALLOW);

  // iOS does not support FingerprintMode::STRICT_MODE
#if !BUILDFLAG(IS_IOS)
  // when kCruxShowStrictFingerprintingMode flag is disabled
  crux_shields_settings()->SetFingerprintMode(FingerprintMode::STRICT_MODE,
                                               kTestUrl);
  // verify it returns FingerprintMode::STANDARD_MODE
  EXPECT_EQ(crux_shields_settings()->GetFingerprintMode(kTestUrl),
            FingerprintMode::STANDARD_MODE);
  // verify underlying FingerprintingControlType is updated
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::DEFAULT);

  // enable kCruxShowStrictFingerprintingMode flag
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeature(
      crux_shields::features::kCruxShowStrictFingerprintingMode);
  crux_shields_settings()->SetFingerprintMode(FingerprintMode::STRICT_MODE,
                                               kTestUrl);
  // verify it returns FingerprintMode::STRICT_MODE
  EXPECT_EQ(crux_shields_settings()->GetFingerprintMode(kTestUrl),
            FingerprintMode::STRICT_MODE);
  // verify underlying FingerprintingControlType is updated
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::BLOCK);
#endif

  // verify other urls remain unchanged
  EXPECT_EQ(
      crux_shields_settings()->GetFingerprintMode(GURL("https://example.com")),
      FingerprintMode::STANDARD_MODE);
  // verify underlying FingerprintingControlType is unchanged
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), GURL("https://example.com")),
            crux_shields::ControlType::DEFAULT);
}

TEST_F(CruxShieldsSettingsServiceTest, DefaultFingerprintMode) {
  // explicitly set so we can verify this is unchanged by updating default
  crux_shields_settings()->SetFingerprintMode(FingerprintMode::STANDARD_MODE,
                                               kTestUrl);

  // verify the initial default values
  EXPECT_EQ(crux_shields_settings()->GetDefaultFingerprintMode(),
            FingerprintMode::STANDARD_MODE);
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), GURL()),
            crux_shields::ControlType::DEFAULT);

  crux_shields_settings()->SetDefaultFingerprintMode(
      FingerprintMode::ALLOW_MODE);
  EXPECT_EQ(crux_shields_settings()->GetDefaultFingerprintMode(),
            FingerprintMode::ALLOW_MODE);
  // verify underlying FingerprintingControlType is updated
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), GURL()),
            crux_shields::ControlType::ALLOW);

  EXPECT_EQ(
      crux_shields_settings()->GetFingerprintMode(GURL("https://example.com")),
      FingerprintMode::ALLOW_MODE);

  // verify explict set fingerprint mode is unchanged
  EXPECT_EQ(crux_shields_settings()->GetFingerprintMode(kTestUrl),
            FingerprintMode::STANDARD_MODE);
  // verify underlying FingerprintingControlType is unchanged
  EXPECT_EQ(crux_shields::GetFingerprintingControlType(
                GetHostContentSettingsMap(), kTestUrl),
            crux_shields::ControlType::DEFAULT);
}

TEST_F(CruxShieldsSettingsServiceTest, NoScriptsEnabled) {
  // verify the initial values
  EXPECT_FALSE(crux_shields_settings()->IsNoScriptEnabled(kTestUrl));
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  kTestUrl),
            crux_shields::ControlType::ALLOW);

  crux_shields_settings()->SetNoScriptEnabled(true, kTestUrl);
  EXPECT_TRUE(crux_shields_settings()->IsNoScriptEnabled(kTestUrl));
  // verify underlying NoScriptControlType is updated
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  kTestUrl),
            crux_shields::ControlType::BLOCK);

  // verify other urls remain unchanged
  EXPECT_FALSE(
      crux_shields_settings()->IsNoScriptEnabled(GURL("https://example.com")));
  // verify underlying NoScriptControlType is unchanged
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  GURL("https://example.com")),
            crux_shields::ControlType::ALLOW);
}

TEST_F(CruxShieldsSettingsServiceTest, NoScriptsEnabledByDefault) {
  // explicitly set so we can verify this is unchanged by updating default
  crux_shields_settings()->SetNoScriptEnabled(false, kTestUrl);

  // verify the initial default values
  EXPECT_FALSE(crux_shields_settings()->IsNoScriptEnabledByDefault());
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  GURL()),
            crux_shields::ControlType::ALLOW);

  crux_shields_settings()->SetNoScriptEnabledByDefault(true);
  EXPECT_TRUE(crux_shields_settings()->IsNoScriptEnabledByDefault());
  EXPECT_TRUE(
      crux_shields_settings()->IsNoScriptEnabled(GURL("https://example.com")));
  // verify underlying NoScriptControlType is updated
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  GURL()),
            crux_shields::ControlType::BLOCK);

  // verify explict set no script enabled setting is unchanged
  EXPECT_FALSE(crux_shields_settings()->IsNoScriptEnabled(kTestUrl));
  // verify underlying NoScriptControlType is unchanged
  EXPECT_EQ(crux_shields::GetNoScriptControlType(GetHostContentSettingsMap(),
                                                  kTestUrl),
            crux_shields::ControlType::ALLOW);
}

class CruxShieldsSettingsServiceShredFeatureTest
    : public CruxShieldsSettingsServiceTest {
 public:
  CruxShieldsSettingsServiceShredFeatureTest() {
    scoped_feature_list_.InitAndEnableFeature(
        crux_shields::features::kCruxShredFeature);
  }

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
};

TEST_F(CruxShieldsSettingsServiceShredFeatureTest, AutoShredMode) {
  // verify the initial values
  EXPECT_EQ(crux_shields_settings()->GetAutoShredMode(kTestUrl),
            AutoShredMode::NEVER);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                kTestUrl, GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::NEVER));

  crux_shields_settings()->SetAutoShredMode(AutoShredMode::LAST_TAB_CLOSED,
                                             kTestUrl);
  EXPECT_EQ(crux_shields_settings()->GetAutoShredMode(kTestUrl),
            AutoShredMode::LAST_TAB_CLOSED);
  // verify underlying AutoShredMode is updated
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                kTestUrl, GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::LAST_TAB_CLOSED));

  crux_shields_settings()->SetAutoShredMode(AutoShredMode::APP_EXIT, kTestUrl);
  EXPECT_EQ(crux_shields_settings()->GetAutoShredMode(kTestUrl),
            AutoShredMode::APP_EXIT);
  // verify underlying AutoShredMode is updated
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                kTestUrl, GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::APP_EXIT));

  // verify other urls remain unchanged
  EXPECT_EQ(
      crux_shields_settings()->GetAutoShredMode(GURL("https://example.com")),
      AutoShredMode::NEVER);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                GURL("https://example.com"), GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::NEVER));
}

TEST_F(CruxShieldsSettingsServiceShredFeatureTest, DefaultAutoShredMode) {
  // explicitly set so we can verify this is unchanged by updating default
  crux_shields_settings()->SetAutoShredMode(AutoShredMode::NEVER, kTestUrl);

  // verify the initial default values
  EXPECT_EQ(crux_shields_settings()->GetDefaultAutoShredMode(),
            AutoShredMode::NEVER);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                GURL(), GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::NEVER));

  crux_shields_settings()->SetDefaultAutoShredMode(
      AutoShredMode::LAST_TAB_CLOSED);
  EXPECT_EQ(crux_shields_settings()->GetDefaultAutoShredMode(),
            AutoShredMode::LAST_TAB_CLOSED);
  EXPECT_EQ(
      crux_shields_settings()->GetAutoShredMode(GURL("https://example.com")),
      AutoShredMode::LAST_TAB_CLOSED);
  // verify underlying AutoShredMode is updated
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                GURL(), GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::LAST_TAB_CLOSED));

  // verify explict set auto shred mode unchanged
  EXPECT_EQ(crux_shields_settings()->GetAutoShredMode(kTestUrl),
            AutoShredMode::NEVER);
  // verify underlying AutoShredMode is unchanged
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                kTestUrl, GURL(),
                crux_shields::AutoShredSetting::kContentSettingsType),
            AutoShredDictFrom(AutoShredMode::NEVER));
}

#if !BUILDFLAG(IS_IOS)
TEST_F(CruxShieldsSettingsServiceTest, DefaultForgetFirstPartyStorage) {
  // verify the initial values
  EXPECT_EQ(crux_shields_settings()->GetForgetFirstPartyStorageEnabled(GURL()),
            false);
  EXPECT_EQ(
      crux_shields_settings()->GetForgetFirstPartyStorageEnabled(kTestUrl),
      false);
}

TEST_F(CruxShieldsSettingsServiceTest, DefaultForgetFirstPartyStorageEnabled) {
  // verify the initial default values
  EXPECT_EQ(crux_shields_settings()->GetForgetFirstPartyStorageEnabled(GURL()),
            false);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                GURL(), GURL(), ContentSettingsType::CRUX_REMEMBER_1P_STORAGE),
            CONTENT_SETTING_ALLOW);
}

TEST_F(CruxShieldsSettingsServiceTest,
       SetForgetFirstPartyStorageEnabledUsesETLD) {
  const GURL test_url("https://brave.com");
  const GURL test_subdomain_url("https://www.brave.com");

  EXPECT_EQ(
      GetHostContentSettingsMap()->GetWebsiteSetting(
          test_url, GURL(), ContentSettingsType::CRUX_REMEMBER_1P_STORAGE),
      CONTENT_SETTING_ALLOW);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                test_subdomain_url, GURL(),
                ContentSettingsType::CRUX_REMEMBER_1P_STORAGE),
            CONTENT_SETTING_ALLOW);

  crux_shields_settings()->SetForgetFirstPartyStorageEnabled(
      true, test_subdomain_url);

  EXPECT_EQ(
      GetHostContentSettingsMap()->GetWebsiteSetting(
          test_url, GURL(), ContentSettingsType::CRUX_REMEMBER_1P_STORAGE),
      CONTENT_SETTING_BLOCK);
  EXPECT_EQ(GetHostContentSettingsMap()->GetWebsiteSetting(
                test_subdomain_url, GURL(),
                ContentSettingsType::CRUX_REMEMBER_1P_STORAGE),
            CONTENT_SETTING_BLOCK);
}
#endif

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_NoSettings) {
  // With no shield settings, should return false
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_ExactDomainMatch) {
  // Tests exact domain matching
  const auto example_com_url = GURL("https://example.com");
  crux_shields_settings()->SetCruxShieldsEnabled(false, example_com_url);
  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_WildcardPattern) {
  // Set shields to BLOCK for wildcard pattern
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("[*.]example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_SubdomainPattern) {
  // Tests specific subdomain patterns
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("sub.example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_AllowSettingIgnored) {
  // Set shields to ALLOW (not BLOCK) - should be ignored
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_ALLOW);

  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_AllHostsPatternIgnored) {
  // Test whildcard hosts pattern
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::CRUX_SHIELDS, CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_MultipleSettings) {
  // Set multiple settings - some matching, some not
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("test.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("other.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_ALLOW);

  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("[*.]example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://other.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://unrelated.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_DifferentSubdomains) {
  // Set shields to BLOCK for specific subdomain
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("mail.test.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  // Should match for test.com ephemeral domain
  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_PortsInPatterns) {
  // Test with patterns that include ports
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("example.com:8080"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com:8080")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_MixedSchemePatterns) {
  // Test with different scheme patterns
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("https://test.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://test.com")));
}

TEST_F(CruxShieldsSettingsServiceTest,
       IsShieldsDisabledOnAnyHostMatchingDomainOf_DeepSubdomainHierarchy) {
  // Test with deeply nested subdomains
  GetHostContentSettingsMap()->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("a.b.c.d.example.com"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);

  EXPECT_TRUE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://example.com")));
  EXPECT_FALSE(
      crux_shields_settings()->IsShieldsDisabledOnAnyHostMatchingDomainOf(
          GURL("https://other.com")));
}

TEST_F(CruxShieldsSettingsServiceTest, PRNGKnownValues) {
  const std::array<std::tuple<GURL, uint64_t>, 2> test_cases = {
      std::make_tuple<>(GURL("http://a.com"), 10450951993123491723UL),
      std::make_tuple<>(GURL("http://b.com"), 2581208260237394178UL),
  };
  for (const auto& c : test_cases) {
    crux_shields::FarblingPRNG prng;
    ASSERT_TRUE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
        std::get<0>(c), {}, &prng));
    EXPECT_EQ(prng(), std::get<1>(c));
  }
}

TEST_F(CruxShieldsSettingsServiceTest, PRNGKnownValuesDifferentSeeds) {
  const std::array<std::tuple<GURL, uint64_t>, 2> test_cases = {
      std::make_tuple<>(GURL("http://a.com"), 10450951993123491723UL),
      std::make_tuple<>(GURL("http://b.com"), 2581208260237394178UL),
  };
  for (const auto& c : test_cases) {
    crux_shields::FarblingPRNG prng;
    ASSERT_TRUE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
        std::get<0>(c), {}, &prng));
    EXPECT_EQ(prng(), std::get<1>(c));
  }
}

TEST_F(CruxShieldsSettingsServiceTest, InvalidDomains) {
  const std::array<GURL, 8> test_cases = {
      GURL("about:blank"),
      GURL("crux://settings"),
      GURL("chrome://version"),
      GURL("file:///etc/passwd"),
      GURL("javascript:alert(1)"),
      GURL("data:text/plain;base64,"),
      GURL(""),
  };
  for (const auto& url : test_cases) {
    crux_shields::FarblingPRNG prng;
    EXPECT_FALSE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
        url, {}, &prng));
    EXPECT_FALSE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
        url, {}, &prng));
  }
}

TEST_F(CruxShieldsSettingsServiceTest, ShieldsDown) {
  const GURL url("http://a.com");
  crux_shields::SetCruxShieldsEnabled(GetHostContentSettingsMap(), false,
                                        url);
  crux_shields::FarblingPRNG prng;
  EXPECT_FALSE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
      url, {}, &prng));
}

TEST_F(CruxShieldsSettingsServiceTest, FingerprintingAllowed) {
  const GURL url("http://a.com");
  crux_shields::SetFingerprintingControlType(
      GetHostContentSettingsMap(), crux_shields::ControlType::ALLOW, url);
  crux_shields::FarblingPRNG prng;
  EXPECT_FALSE(crux_shields_settings()->MakePseudoRandomGeneratorForURL(
      url, {}, &prng));
}

// Farbling token related tests.

class CruxShieldsSettingsFarblingTest
    : public CruxShieldsSettingsServiceTest,
      public testing::WithParamInterface<bool> {
 public:
  CruxShieldsSettingsFarblingTest() {
    if (GetParam()) {
      scoped_feature_list_.InitWithFeatures(
          {crux_shields::features::kCruxFarblingTokenReset}, {});
    } else {
      scoped_feature_list_.InitWithFeatures(
          {}, {crux_shields::features::kCruxFarblingTokenReset});
    }
  }

  bool IsFarblingTokenResetEnabled() const { return GetParam(); }

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
};

INSTANTIATE_TEST_SUITE_P(
    /* no prefix */,
    CruxShieldsSettingsFarblingTest,
    testing::Bool(),
    [](const testing::TestParamInfo<bool>& info) {
      return info.param
                 ? "CruxShieldsSettingsFarblingTest_FarblingTokenResetEnabled"
                 : "CruxShieldsSettingsFarblingTest_"
                   "FarblingTokenResetDisabled";
    });

// Unsupported schemes (chrome://, about:blank, data:, invalid URL) must return
// the zero token because shields are not active there.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_UnsupportedScheme_ReturnsZeroToken) {
  const base::Token zero;
  EXPECT_EQ(zero, crux_shields_settings()->GetFarblingToken(
                      GURL("chrome://settings"), {}));
  EXPECT_EQ(zero, crux_shields_settings()->GetFarblingToken(
                      GURL("about:blank"), {}));
  EXPECT_EQ(zero, crux_shields_settings()->GetFarblingToken(
                      GURL("data:text/html,<h1>hello</h1>"), {}));
  EXPECT_EQ(zero, crux_shields_settings()->GetFarblingToken(
                      GURL("file:///etc/hosts"), {}));
  EXPECT_EQ(zero, crux_shields_settings()->GetFarblingToken(GURL(), {}));
}

// HTTP and HTTPS URLs must produce a non-zero token.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_HttpAndHttps_ReturnNonZeroToken) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));
  EXPECT_FALSE(crux_shields_settings()
                   ->GetFarblingToken(GURL("http://example.com"), {})
                   .is_zero());
  EXPECT_FALSE(crux_shields_settings()
                   ->GetFarblingToken(GURL("https://example.com"), {})
                   .is_zero());
}

// Two URLs with the same origin but different paths must share the same token,
// because the path is stripped when deriving the effective URL.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_SameOrigin_DifferentPaths_SameToken) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));
  const auto t1 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com/page1"), {});
  const auto t2 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com/page2?q=1#anchor"), {});
  EXPECT_EQ(t1, t2);
}

// Two completely different origins must get different tokens.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_DifferentOrigins_DifferentTokens) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  const auto t1 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), {});
  const auto t2 =
      crux_shields_settings()->GetFarblingToken(GURL("https://other.com"), {});
  EXPECT_NE(t1, t2);
}

// A subdomain and its root domain share the same token as they map to same
// schemeful site (eTLD+1 + scheme).
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_SubdomainAndRoot_ShareToken) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  const auto root = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), {});
  const auto sub = crux_shields_settings()->GetFarblingToken(
      GURL("https://sub.example.com"), {});
  EXPECT_EQ(root, sub);
}

// Calling GetFarblingToken twice for the same URL must return the same token.
// This verifies that the token is persisted in HostContentSettingsMap and not
// regenerated on every call.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_IsStableAcrossMultipleCalls) {
  const auto t1 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), {});
  const auto t2 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), {});
  EXPECT_EQ(t1, t2);
  EXPECT_FALSE(t1.is_zero());
}

// Providing additional_entropy must produce a token different from the base
// token for the same URL.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_AdditionalEntropy_ChangesToken) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  const auto base_token = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), {});
  constexpr std::array<uint8_t, 4> entropy = {0x01, 0x02, 0x03, 0x04};
  const auto derived_token = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), entropy);
  EXPECT_NE(base_token, derived_token);
}

// Two calls with the same URL and the same additional_entropy must produce the
// same derived token (the XOR derivation is deterministic given a stable base).
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_SameEntropy_ProducesSameDerivedToken) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  constexpr std::array<uint8_t, 4> entropy = {0x05, 0x06, 0x07, 0x08};
  const auto t1 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), entropy);
  const auto t2 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), entropy);
  EXPECT_EQ(t1, t2);
}

// Two calls with the same URL but different additional_entropy values must
// produce different derived tokens.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_DifferentEntropy_ProducesDifferentDerivedTokens) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  constexpr std::array<uint8_t, 4> entropy_a = {0xAA, 0xBB, 0xCC, 0xDD};
  constexpr std::array<uint8_t, 4> entropy_b = {0x11, 0x22, 0x33, 0x44};
  const auto t1 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), entropy_a);
  const auto t2 = crux_shields_settings()->GetFarblingToken(
      GURL("https://example.com"), entropy_b);
  EXPECT_NE(t1, t2);
}

// The base token (no entropy) is unaffected by what another origin's derived
// token looks like: each origin owns its own stored base token.
TEST_P(CruxShieldsSettingsFarblingTest,
       FarblingToken_PerOrigin_TokensAreIndependent) {
  crux_shields::ScopedStableFarblingTokensForTesting scoped_seed(
      1, base::Token(0, 1));

  constexpr std::array<uint8_t, 4> entropy = {0x01, 0x02, 0x03, 0x04};
  const auto derived_a = crux_shields_settings()->GetFarblingToken(
      GURL("https://a.com"), entropy);
  const auto derived_b = crux_shields_settings()->GetFarblingToken(
      GURL("https://b.com"), entropy);
  // Different origins → different base tokens → different derived tokens even
  // with identical entropy.
  EXPECT_NE(derived_a, derived_b);
}

// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"

#include <memory>
#include <utility>

#include "base/files/scoped_temp_dir.h"
#include "base/test/scoped_feature_list.h"
#include "crux/browser/profiles/crux_profile_manager.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/common/crux_shield_utils.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/constants/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/cookie_settings_factory.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "components/content_settings/core/browser/cookie_settings.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/content_settings/core/common/content_settings_pattern.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "components/content_settings/core/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/test/browser_task_environment.h"
#include "content/public/test/test_utils.h"
#include "testing/gtest/include/gtest/gtest.h"

using crux_shields::ControlType;
using crux_shields::ControlTypeFromString;
using crux_shields::ControlTypeToString;
using crux_shields::DomainBlockingType;
using crux_shields::GetPatternFromURL;
using crux_shields::features::kCruxDomainBlock;

class CruxShieldsUtilTest : public testing::Test {
 public:
  CruxShieldsUtilTest() = default;
  CruxShieldsUtilTest(const CruxShieldsUtilTest&) = delete;
  CruxShieldsUtilTest& operator=(const CruxShieldsUtilTest&) = delete;
  ~CruxShieldsUtilTest() override = default;

  void SetUp() override {
    ASSERT_TRUE(temp_dir_.CreateUniqueTempDir());
    TestingBrowserProcess::GetGlobal()->SetProfileManager(
        CreateProfileManagerForTest());
    TestingProfile::Builder builder;
    builder.SetPath(temp_dir_.GetPath());
    profile_ = builder.Build();
    g_browser_process->profile_manager()->InitProfileUserPrefs(profile_.get());
  }

  void TearDown() override {
    shields_service_.reset();
    profile_.reset();
    TestingBrowserProcess::GetGlobal()->SetProfileManager(nullptr);
    content::RunAllTasksUntilIdle();
  }

  TestingProfile* profile() { return profile_.get(); }

  HostContentSettingsMap* map() {
    return HostContentSettingsMapFactory::GetForProfile(profile());
  }

  crux_shields::CruxShieldsSettingsService* shields_service() {
    if (!shields_service_) {
      shields_service_ =
          std::make_unique<crux_shields::CruxShieldsSettingsService>(
              *map(), nullptr, profile()->GetPrefs());
    }
    return shields_service_.get();
  }

  void ExpectDomainBlockingType(const GURL& url,
                                DomainBlockingType domain_blocking_type) {
    auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
    auto setting = crux_shields::GetDomainBlockingType(map, url);
    EXPECT_EQ(domain_blocking_type, setting);
  }

 private:
  std::unique_ptr<CruxProfileManager> CreateProfileManagerForTest() {
    return std::make_unique<CruxProfileManagerWithoutInit>(
        temp_dir_.GetPath());
  }

  base::ScopedTempDir temp_dir_;
  content::BrowserTaskEnvironment task_environment_;
  std::unique_ptr<TestingProfile> profile_;
  std::unique_ptr<crux_shields::CruxShieldsSettingsService> shields_service_;
};

class CruxShieldsUtilDomainBlockFeatureTest : public CruxShieldsUtilTest {
 public:
  CruxShieldsUtilDomainBlockFeatureTest() {
    feature_list_.InitAndDisableFeature(kCruxDomainBlock);
  }

 private:
  base::test::ScopedFeatureList feature_list_;
};

TEST_F(CruxShieldsUtilTest, GetPatternFromURL) {
  // wildcard
  auto pattern = GetPatternFromURL(GURL());
  EXPECT_EQ(ContentSettingsPattern::Wildcard(), pattern);

  // scheme is a wildcard, should match any scheme
  pattern = GetPatternFromURL(GURL("http://brave.com"));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com/path1")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com/path2")));
  EXPECT_TRUE(pattern.Matches(GURL("https://brave.com")));
  EXPECT_TRUE(pattern.Matches(GURL("ftp://brave.com")));
  EXPECT_FALSE(pattern.Matches(GURL("http://subdomain.brave.com")));
  EXPECT_FALSE(pattern.Matches(GURL("http://brave2.com")));

  // path is a wildcard
  pattern = GetPatternFromURL(GURL("http://brave.com/path1"));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com/path1")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com/path2")));
  EXPECT_FALSE(pattern.Matches(GURL("http://subdomain.brave.com")));
  EXPECT_FALSE(pattern.Matches(GURL("http://brave2.com")));

  // port is a wildcard
  pattern = GetPatternFromURL(GURL("http://brave.com:8080"));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com:8080")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com:8080/path1")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com:8080/path2")));
  EXPECT_TRUE(pattern.Matches(GURL("http://brave.com:5555")));
  EXPECT_TRUE(pattern.Matches(GURL("https://brave.com")));
  EXPECT_TRUE(pattern.Matches(GURL("https://brave.com:8080")));
  EXPECT_FALSE(pattern.Matches(GURL("http://subdomain.brave.com")));
  EXPECT_FALSE(pattern.Matches(GURL("http://brave2.com")));

  // with implied port
  pattern = GetPatternFromURL(GURL("https://brianbondy.com"));
  EXPECT_EQ(pattern.ToString(), "brianbondy.com");
  pattern = GetPatternFromURL(GURL("http://brianbondy.com"));
  EXPECT_EQ(pattern.ToString(), "brianbondy.com");
  // with specified port
  pattern = GetPatternFromURL(GURL("http://brianbondy.com:8080"));
  EXPECT_EQ(pattern.ToString(), "brianbondy.com");
}

TEST_F(CruxShieldsUtilTest, ControlTypeToString) {
  EXPECT_EQ("block", ControlTypeToString(ControlType::BLOCK));
  EXPECT_EQ("allow", ControlTypeToString(ControlType::ALLOW));
  EXPECT_EQ("block_third_party",
            ControlTypeToString(ControlType::BLOCK_THIRD_PARTY));
}

TEST_F(CruxShieldsUtilTest, ControlTypeFromString) {
  EXPECT_EQ(ControlType::BLOCK, ControlTypeFromString("block"));
  EXPECT_EQ(ControlType::ALLOW, ControlTypeFromString("allow"));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY,
            ControlTypeFromString("block_third_party"));
}

/* CRUX_SHIELDS CONTROL */
TEST_F(CruxShieldsUtilTest, SetCruxShieldsEnabled_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  crux_shields::SetCruxShieldsEnabled(map, false, GURL("http://brave.com"));
  // setting should apply to origin
  auto setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                        ContentSettingsType::CRUX_SHIELDS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // setting should apply to different scheme
  setting = map->GetContentSetting(GURL("https://brave.com"), GURL(),
                                   ContentSettingsType::CRUX_SHIELDS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // setting should not apply to default
  setting = map->GetContentSetting(GURL(), GURL(),
                                   ContentSettingsType::CRUX_SHIELDS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  GURL host2("http://host2.com");
  GURL host1("http://host1.com");
  // Set shields as disabled for initial value.
  crux_shields::SetCruxShieldsEnabled(map, false, host1);
  // host2.com is enabled by default
  setting =
      map->GetContentSetting(host2, GURL(), ContentSettingsType::CRUX_SHIELDS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // Set policy to disable shields for specific domain.
  base::ListValue disabled_list;
  disabled_list.Append("[*.]host2.com");
  disabled_list.Append("*.*");
  profile()->GetTestingPrefService()->SetManagedPref(
      kManagedCruxShieldsDisabledForUrls, std::move(disabled_list));

  base::ListValue enabled_list;
  enabled_list.Append("[*.]host1.com");
  profile()->GetTestingPrefService()->SetManagedPref(
      kManagedCruxShieldsEnabledForUrls, std::move(enabled_list));

  // setting should apply block to origin.
  setting =
      map->GetContentSetting(host2, GURL(), ContentSettingsType::CRUX_SHIELDS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  crux_shields::SetCruxShieldsEnabled(map, true, host2);

  // setting should not be changed.
  EXPECT_FALSE(crux_shields::IsCruxShieldsEnabled(map, host2));

  // setting should apply enabled to origin.
  EXPECT_TRUE(crux_shields::IsCruxShieldsEnabled(map, host1));
  crux_shields::SetCruxShieldsEnabled(map, false, host1);
  // setting should not be changed.
  EXPECT_TRUE(crux_shields::IsCruxShieldsEnabled(map, host1));

  // setting should not apply to default
  EXPECT_TRUE(crux_shields::IsCruxShieldsEnabled(map, GURL()));
}

TEST_F(CruxShieldsUtilTest, SetCruxShieldsEnabled_IsNotHttpHttps) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("chrome://preferences"));
  EXPECT_EQ(false, setting);
  crux_shields::SetCruxShieldsEnabled(map, ControlType::ALLOW,
                                        GURL("chrome://preferences"));
  setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("chrome://preferences"));
  EXPECT_EQ(false, setting);

  setting = crux_shields::IsCruxShieldsEnabled(map, GURL("about:blank"));
  EXPECT_EQ(false, setting);
  crux_shields::SetCruxShieldsEnabled(map, ControlType::ALLOW,
                                        GURL("about:blank"));
  setting = crux_shields::IsCruxShieldsEnabled(map, GURL("about:blank"));
  EXPECT_EQ(false, setting);
}

TEST_F(CruxShieldsUtilTest, IsCruxShieldsEnabled_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  auto setting = crux_shields::IsCruxShieldsEnabled(map, GURL());
  EXPECT_EQ(true, setting);
  setting = crux_shields::IsCruxShieldsEnabled(map, GURL("http://brave.com"));
  EXPECT_EQ(true, setting);
  setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("https://brave.com"));
  EXPECT_EQ(true, setting);

  /* BLOCK */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://brave.com/*"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_SHIELDS,
      CONTENT_SETTING_BLOCK);
  setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("http://brave.com/*"));
  EXPECT_EQ(false, setting);
  // https in unchanged
  setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("https://brave.com"));
  EXPECT_EQ(true, setting);
  // default is unchanged
  setting = crux_shields::IsCruxShieldsEnabled(map, GURL());
  EXPECT_EQ(true, setting);
}

TEST_F(CruxShieldsUtilTest, IsCruxShieldsEnabled_IsNotHttpHttps) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto setting =
      crux_shields::IsCruxShieldsEnabled(map, GURL("chrome://preferences"));
  EXPECT_EQ(false, setting);

  setting = crux_shields::IsCruxShieldsEnabled(map, GURL("about:blank"));
  EXPECT_EQ(false, setting);
}

/* AD CONTROL */
TEST_F(CruxShieldsUtilTest, SetAdControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  // settings should be default
  auto setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  /* ALLOW */
  crux_shields::SetAdControlType(map, ControlType::ALLOW, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // override should apply to all origins
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  /* BLOCK */
  crux_shields::SetAdControlType(map, ControlType::BLOCK, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // override should apply to all origins
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
}

TEST_F(CruxShieldsUtilTest, SetAdControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  crux_shields::SetAdControlType(map, ControlType::ALLOW,
                                  GURL("http://brave.com"));
  // setting should apply to origin
  auto setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                        ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // setting should also apply to different scheme
  setting = map->GetContentSetting(GURL("https://brave.com"), GURL(),
                                   ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // setting should not apply to default
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::CRUX_ADS);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
}

TEST_F(CruxShieldsUtilTest, GetAdControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  auto setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);

  /* ALLOW */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::CRUX_ADS, CONTENT_SETTING_ALLOW);
  setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);

  /* BLOCK */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::CRUX_ADS, CONTENT_SETTING_BLOCK);
  setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);
}

TEST_F(CruxShieldsUtilTest, GetAdControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  auto setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting = crux_shields::GetAdControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting = crux_shields::GetAdControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);

  /* ALLOW */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://brave.com/*"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_ADS,
      CONTENT_SETTING_ALLOW);
  setting = crux_shields::GetAdControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);

  // https in unchanged
  setting = crux_shields::GetAdControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  // default is unchanged
  setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);

  /* BLOCK */
  // change default to allow
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::CRUX_ADS, CONTENT_SETTING_ALLOW);
  setting = crux_shields::GetAdControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting = crux_shields::GetAdControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);

  // set override to block
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://brave.com/*"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::CRUX_ADS,
      CONTENT_SETTING_BLOCK);
  setting = crux_shields::GetAdControlType(map, GURL("http://brave.com/*"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  // https in unchanged
  setting = crux_shields::GetAdControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  // default is unchanged
  setting = crux_shields::GetAdControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);
}

TEST_F(CruxShieldsUtilTest, GetAdControlType_ManagedPref) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCruxAdblockSetting,
      base::Value(CONTENT_SETTING_ALLOW));
  EXPECT_EQ(ControlType::ALLOW, crux_shields::GetAdControlType(map, GURL()));
  EXPECT_EQ(ControlType::ALLOW,
            crux_shields::GetAdControlType(map, GURL("http://brave.com")));

  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCruxAdblockSetting,
      base::Value(CONTENT_SETTING_BLOCK));
  EXPECT_EQ(ControlType::BLOCK, crux_shields::GetAdControlType(map, GURL()));
  EXPECT_EQ(ControlType::BLOCK,
            crux_shields::GetAdControlType(map, GURL("http://brave.com")));
}

/* COOKIE CONTROL */
TEST_F(CruxShieldsUtilTest, SetCookieControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());
  /* ALLOW */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::ALLOW, GURL());
  auto setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  // setting should apply to all urls
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  EXPECT_FALSE(cookies->ShouldBlockThirdPartyCookies());
  setting =
      map->GetContentSetting(GURL("http://brave.com"), GURL("http://brave.com"),
                             ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  /* BLOCK */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  setting = map->GetContentSetting(GURL(), GURL("https://firstParty"),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  EXPECT_TRUE(cookies->ShouldBlockThirdPartyCookies());
  // setting should apply to all urls
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  setting = map->GetContentSetting(GURL("http://brave.com"),
                                   GURL("https://firstParty"),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // Ensure BLOCK with kCookieControlsMode == kOff still blocks all cookies.
  profile()->GetPrefs()->SetInteger(
      ::prefs::kCookieControlsMode,
      static_cast<int>(content_settings::CookieControlsMode::kOff));
  EXPECT_FALSE(cookies->ShouldBlockThirdPartyCookies());
  // setting should apply to all urls
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);
  setting = map->GetContentSetting(GURL("http://brave.com"),
                                   GURL("https://firstParty"),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  /* BLOCK_THIRD_PARTY */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK_THIRD_PARTY, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  EXPECT_TRUE(cookies->ShouldBlockThirdPartyCookies());
  setting = map->GetContentSetting(GURL(), GURL("https://firstParty"),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // setting should apply to all urls
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  EXPECT_TRUE(cookies->ShouldBlockThirdPartyCookies());
  setting =
      map->GetContentSetting(GURL("http://brave.com"), GURL("http://brave.com"),
                             ContentSettingsType::COOKIES);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  EXPECT_TRUE(cookies->ShouldBlockThirdPartyCookies());
}

TEST_F(CruxShieldsUtilTest, SetCookieControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  crux_shields::SetCookieControlType(
      map, profile()->GetPrefs(), ControlType::ALLOW, GURL("http://brave.com"));
  // override should apply to origin
  auto setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);

  // override should also apply to different scheme
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
}

TEST_F(CruxShieldsUtilTest, GetCookieControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  EXPECT_EQ(CONTENT_SETTING_ALLOW,
            map->GetContentSetting(GURL::EmptyGURL(), GURL::EmptyGURL(),
                                   ContentSettingsType::CRUX_COOKIES));
  auto setting =
      crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  /* ALLOW */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::ALLOW, GURL());
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);

  /* BLOCK */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK, GURL());
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);

  /* BLOCK_THIRD_PARTY */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK_THIRD_PARTY, GURL());
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  // Setting CONTENT_SETTING_DEFAULT doesn't produce any CHECKS or crashes.
  map->SetDefaultContentSetting(ContentSettingsType::CRUX_COOKIES,
                                CONTENT_SETTING_DEFAULT);
}

TEST_F(CruxShieldsUtilTest, GetCookieControlType_WithUserSettings) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  struct CookieState {
    bool block_first_party = false;
    bool block_third_party = false;
  };

  auto get_effective_cookie_state =
      [](content_settings::CookieSettings* cookie_settings,
         const GURL& url) -> CookieState {
    const auto first_party_blocked =
        cookie_settings->GetCookieSetting(
            url, net::SiteForCookies::FromUrl(url), url,
            net::CookieSettingOverrides(), nullptr) == CONTENT_SETTING_BLOCK;

    const auto third_party_blocked =
        cookie_settings->GetCookieSetting(
            GURL::EmptyGURL(), net::SiteForCookies(), url,
            net::CookieSettingOverrides(), nullptr) == CONTENT_SETTING_BLOCK;

    return {first_party_blocked, third_party_blocked};
  };

  auto cookies_settings =
      get_effective_cookie_state(cookies.get(), GURL("http://brave.com"));
  EXPECT_FALSE(cookies_settings.block_first_party);
  EXPECT_TRUE(cookies_settings.block_third_party);

  // block all
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(),
      ContentSettingsPattern::FromURL(GURL("http://brave.com")),
      ContentSettingsType::COOKIES, CONTENT_SETTING_BLOCK);

  auto setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                     GURL("http://brave.com"));
  // User settings doesn't affect CRUX_COOKIES
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  cookies_settings =
      get_effective_cookie_state(cookies.get(), GURL("http://brave.com"));
  EXPECT_TRUE(cookies_settings.block_first_party);
  EXPECT_TRUE(cookies_settings.block_third_party);

  crux_shields::SetCookieControlType(
      map, profile()->GetPrefs(), ControlType::ALLOW, GURL("http://brave.com"));
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  // User settings still doesn't affect CRUX_COOKIES
  EXPECT_EQ(ControlType::ALLOW, setting);

  cookies_settings =
      get_effective_cookie_state(cookies.get(), GURL("http://brave.com"));
  EXPECT_FALSE(cookies_settings.block_first_party);
  EXPECT_FALSE(cookies_settings.block_third_party);
}

TEST_F(CruxShieldsUtilTest, GetCookieControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  auto setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  /* ALLOW */
  crux_shields::SetCookieControlType(
      map, profile()->GetPrefs(), ControlType::ALLOW, GURL("http://brave.com"));
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  /* BLOCK */
  crux_shields::SetCookieControlType(
      map, profile()->GetPrefs(), ControlType::BLOCK, GURL("http://brave.com"));
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);

  /* BLOCK_THIRD_PARTY */
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK_THIRD_PARTY,
                                      GURL("http://brave.com"));
  setting = crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);
  setting = crux_shields::GetCookieControlType(map, cookies.get(), GURL());
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY, setting);
}

TEST_F(CruxShieldsUtilTest,
       GetCookieControlType_ManagedPrefOverridesBlockAllCookies) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  // Set initial value to block all cookies.
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK, GURL());
  crux_shields::SetCookieControlType(
      map, profile()->GetPrefs(), ControlType::BLOCK, GURL("http://brave.com"));

  // Set policy to allow cookies.
  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCookiesSetting, base::Value(CONTENT_SETTING_ALLOW));

  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY,
            crux_shields::GetCookieControlType(map, cookies.get(), GURL()));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY,
            crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com")));
}

TEST_F(CruxShieldsUtilTest,
       GetCookieControlType_ManagedPrefOverridesBlockThirdPartyCookies) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  auto cookies = CookieSettingsFactory::GetForProfile(profile());

  // Set initial value to block third party cookies.
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK_THIRD_PARTY, GURL());
  crux_shields::SetCookieControlType(map, profile()->GetPrefs(),
                                      ControlType::BLOCK_THIRD_PARTY,
                                      GURL("http://brave.com"));

  // Set policy to block all cookies.
  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCookiesSetting, base::Value(CONTENT_SETTING_BLOCK));

  EXPECT_EQ(ControlType::BLOCK,
            crux_shields::GetCookieControlType(map, cookies.get(), GURL()));
  EXPECT_EQ(ControlType::BLOCK,
            crux_shields::GetCookieControlType(map, cookies.get(),
                                                GURL("http://brave.com")));
}

/* FINGERPRINTING CONTROL */
TEST_F(CruxShieldsUtilTest, SetFingerprintingControlType_Default) {
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeature(
      crux_shields::features::kCruxShowStrictFingerprintingMode);

  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  // setting should be default to start with
  auto type = crux_shields::GetFingerprintingControlType(map, GURL());
  EXPECT_EQ(ControlType::DEFAULT, type);
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::DEFAULT, type);

  /* ALLOW */
  crux_shields::SetFingerprintingControlType(map, ControlType::ALLOW, GURL());
  type = crux_shields::GetFingerprintingControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, type);

  // setting should apply to all urls
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, type);

  /* BLOCK */
  crux_shields::SetFingerprintingControlType(map, ControlType::BLOCK, GURL());
  type = crux_shields::GetFingerprintingControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, type);

  // setting should apply to all urls
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, type);

  /* DEFAULT */
  crux_shields::SetFingerprintingControlType(map, ControlType::DEFAULT,
                                              GURL());
  type = crux_shields::GetFingerprintingControlType(map, GURL());
  EXPECT_EQ(ControlType::DEFAULT, type);

  // setting should apply to all urls
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::DEFAULT, type);

  /* Global ALLOW and Site explicit DEFAULT */
  crux_shields::SetFingerprintingControlType(map, ControlType::ALLOW, GURL());
  crux_shields::SetFingerprintingControlType(map, ControlType::DEFAULT,
                                              GURL("http://brave.com"));
  // Site should have DEFAULT if it's explicitly set.
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::DEFAULT, type);

  /* Global BLOCK and Site explicit DEFAULT */
  crux_shields::SetFingerprintingControlType(map, ControlType::BLOCK, GURL());
  // Site should have DEFAULT if it's explicitly set.
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::DEFAULT, type);
}

TEST_F(CruxShieldsUtilTest, SetFingerprintingControlType_ForOrigin) {
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitAndEnableFeature(
      crux_shields::features::kCruxShowStrictFingerprintingMode);

  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  crux_shields::SetFingerprintingControlType(map, ControlType::ALLOW,
                                              GURL("http://brave.com"));
  auto type = crux_shields::GetFingerprintingControlType(
      map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, type);
  // override should also apply to different scheme
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("https://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, type);

  crux_shields::SetFingerprintingControlType(map, ControlType::BLOCK,
                                              GURL("http://brave.com"));
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, type);
  // override should also apply to different scheme
  type = crux_shields::GetFingerprintingControlType(map,
                                                     GURL("https://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, type);

  // override should not apply to default
  type = crux_shields::GetFingerprintingControlType(map, GURL());
  EXPECT_EQ(ControlType::DEFAULT, type);
}

TEST_F(CruxShieldsUtilTest, GetFingerprintingControlType_ManagedPref) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  profile()->GetTestingPrefService()->SetManagedPref(
      kManagedDefaultCruxFingerprintingV2, base::Value(CONTENT_SETTING_ALLOW));
  EXPECT_EQ(ControlType::ALLOW,
            crux_shields::GetFingerprintingControlType(map, GURL()));
  EXPECT_EQ(ControlType::ALLOW, crux_shields::GetFingerprintingControlType(
                                    map, GURL("http://brave.com")));

  profile()->GetTestingPrefService()->SetManagedPref(
      kManagedDefaultCruxFingerprintingV2, base::Value(CONTENT_SETTING_ASK));
  EXPECT_EQ(ControlType::DEFAULT,
            crux_shields::GetFingerprintingControlType(map, GURL()));
  EXPECT_EQ(ControlType::DEFAULT, crux_shields::GetFingerprintingControlType(
                                      map, GURL("http://brave.com")));
}

/* HTTPS UPGRADE */
TEST_F(CruxShieldsUtilTest, GetHttpsUpgradeControlType_ManagedPref) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCruxHttpsUpgrade,
      base::Value(CONTENT_SETTING_ALLOW));
  EXPECT_EQ(ControlType::ALLOW,
            crux_shields::GetHttpsUpgradeControlType(map, GURL()));
  EXPECT_EQ(ControlType::ALLOW, crux_shields::GetHttpsUpgradeControlType(
                                    map, GURL("http://brave.com")));

  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCruxHttpsUpgrade,
      base::Value(CONTENT_SETTING_BLOCK));
  EXPECT_EQ(ControlType::BLOCK,
            crux_shields::GetHttpsUpgradeControlType(map, GURL()));
  EXPECT_EQ(ControlType::BLOCK, crux_shields::GetHttpsUpgradeControlType(
                                    map, GURL("http://brave.com")));

  profile()->GetTestingPrefService()->SetManagedPref(
      prefs::kManagedDefaultCruxHttpsUpgrade,
      base::Value(CONTENT_SETTING_ASK));
  EXPECT_EQ(ControlType::BLOCK_THIRD_PARTY,
            crux_shields::GetHttpsUpgradeControlType(map, GURL()));
  EXPECT_EQ(
      ControlType::BLOCK_THIRD_PARTY,
      crux_shields::GetHttpsUpgradeControlType(map, GURL("http://brave.com")));
}

/* NOSCRIPT CONTROL */
TEST_F(CruxShieldsUtilTest, SetNoScriptControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  // settings should be default
  auto setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  /* BLOCK */
  crux_shields::SetNoScriptControlType(map, ControlType::BLOCK, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // override should apply to all origins
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  /* ALLOW */
  crux_shields::SetNoScriptControlType(map, ControlType::ALLOW, GURL());
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);

  // override should apply to all origins
  setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                   ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
}

TEST_F(CruxShieldsUtilTest, SetNoScriptControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  crux_shields::SetNoScriptControlType(map, ControlType::BLOCK,
                                        GURL("http://brave.com"));
  // setting should apply to origin
  auto setting = map->GetContentSetting(GURL("http://brave.com"), GURL(),
                                        ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // setting should also apply to different scheme
  setting = map->GetContentSetting(GURL("https://brave.com"), GURL(),
                                   ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_BLOCK, setting);

  // setting should not apply to default
  setting =
      map->GetContentSetting(GURL(), GURL(), ContentSettingsType::JAVASCRIPT);
  EXPECT_EQ(CONTENT_SETTING_ALLOW, setting);
}

TEST_F(CruxShieldsUtilTest, GetNoScriptControlType_Default) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  auto setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);

  /* BLOCK */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::JAVASCRIPT, CONTENT_SETTING_BLOCK);
  setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);

  /* ALLOW */
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::JAVASCRIPT, CONTENT_SETTING_ALLOW);
  setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);
}

TEST_F(CruxShieldsUtilTest, GetNoScriptControlType_ForOrigin) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());

  auto setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);

  /* BLOCK */
  // set override to block
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://brave.com/*"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::JAVASCRIPT,
      CONTENT_SETTING_BLOCK);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("http://brave.com/*"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  // https in unchanged
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);
  // default is unchanged
  setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::ALLOW, setting);

  /* ALLOW */
  // change default to block
  map->SetContentSettingCustomScope(
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(),
      ContentSettingsType::JAVASCRIPT, CONTENT_SETTING_BLOCK);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);

  map->SetContentSettingCustomScope(
      ContentSettingsPattern::FromString("http://brave.com/*"),
      ContentSettingsPattern::Wildcard(), ContentSettingsType::JAVASCRIPT,
      CONTENT_SETTING_ALLOW);
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("http://brave.com"));
  EXPECT_EQ(ControlType::ALLOW, setting);

  // https in unchanged
  setting =
      crux_shields::GetNoScriptControlType(map, GURL("https://brave.com"));
  EXPECT_EQ(ControlType::BLOCK, setting);
  // default is unchanged
  setting = crux_shields::GetNoScriptControlType(map, GURL());
  EXPECT_EQ(ControlType::BLOCK, setting);
}

// Should not do domain blocking if domain blocking feature is disabled
TEST_F(CruxShieldsUtilDomainBlockFeatureTest, GetDomainBlockingType) {
  ExpectDomainBlockingType(GURL("https://brave.com"),
                           DomainBlockingType::kNone);
}

// Should not do domain blocking if Crux Shields is down
TEST_F(CruxShieldsUtilTest, GetDomainBlockingType_ShieldsDown) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  GURL url = GURL("https://brave.com");
  crux_shields::SetCruxShieldsEnabled(map, false, url);
  ExpectDomainBlockingType(url, DomainBlockingType::kNone);
}

// Should not do domain blocking on non-HTTP(S) URLs
TEST_F(CruxShieldsUtilTest, GetDomainBlockingType_IsNotHttpHttps) {
  ExpectDomainBlockingType(GURL("chrome://preferences"),
                           DomainBlockingType::kNone);
  ExpectDomainBlockingType(GURL("about:blank"), DomainBlockingType::kNone);
}

// Should not do domain blocking unless ad blocking is "aggressive"
TEST_F(CruxShieldsUtilTest, GetDomainBlockingType_ControlTypes) {
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile());
  const GURL url = GURL("https://brave.com");

  const struct TestCase {
    ControlType ad_control_type;
    ControlType cosmetic_filtering_control_type;
    DomainBlockingType expected_blocking_type;
  } kTestCases[] = {
      {ControlType::ALLOW, ControlType::ALLOW, DomainBlockingType::kNone},
      {ControlType::ALLOW, ControlType::BLOCK_THIRD_PARTY,
       DomainBlockingType::kNone},
      {ControlType::ALLOW, ControlType::BLOCK, DomainBlockingType::kNone},
      {ControlType::BLOCK, ControlType::ALLOW, DomainBlockingType::kNone},
      {ControlType::BLOCK, ControlType::BLOCK_THIRD_PARTY,
       DomainBlockingType::k1PES},
      {ControlType::BLOCK, ControlType::BLOCK, DomainBlockingType::kAggressive},
  };

  for (const auto& test_case : kTestCases) {
    SCOPED_TRACE(testing::Message()
                 << static_cast<int>(test_case.ad_control_type)
                 << static_cast<int>(test_case.cosmetic_filtering_control_type)
                 << static_cast<int>(test_case.expected_blocking_type));
    crux_shields::SetAdControlType(map, test_case.ad_control_type, url);
    crux_shields::SetCosmeticFilteringControlType(
        map, test_case.cosmetic_filtering_control_type, url);
    ExpectDomainBlockingType(url, test_case.expected_blocking_type);
  }
}

// Should do 1PES domain blocking if domain blocking feature is enabled.
TEST_F(CruxShieldsUtilTest, GetDomainBlockingType) {
  ExpectDomainBlockingType(GURL("https://brave.com"),
                           DomainBlockingType::k1PES);
}

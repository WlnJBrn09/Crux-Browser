/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <memory>
#include <string_view>

#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_component_updater/browser/local_data_files_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/webcompat/content/browser/webcompat_exceptions_service.h"
#include "crux/components/webcompat/core/common/features.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile_manager.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/origin.h"

using crux_shields::ControlType;
using content_settings::mojom::ContentSettingsType;
using enum ContentSettingsType;
using crux_component_updater::LocalDataFilesService;
using crux_component_updater::LocalDataFilesServiceFactory;

namespace {

struct TestCase {
  const char* name;
  const ContentSettingsType type;
};

constexpr TestCase kTestCases[] = {
    {"all-fingerprinting", CRUX_FINGERPRINTING_V2},
    {"audio", CRUX_WEBCOMPAT_AUDIO},
    {"canvas", CRUX_WEBCOMPAT_CANVAS},
    {"device-memory", CRUX_WEBCOMPAT_DEVICE_MEMORY},
    {"eventsource-pool", CRUX_WEBCOMPAT_EVENT_SOURCE_POOL},
    {"font", CRUX_WEBCOMPAT_FONT},
    {"hardware-concurrency", CRUX_WEBCOMPAT_HARDWARE_CONCURRENCY},
    {"keyboard", CRUX_WEBCOMPAT_KEYBOARD},
    {"language", CRUX_WEBCOMPAT_LANGUAGE},
    {"media-devices", CRUX_WEBCOMPAT_MEDIA_DEVICES},
    {"plugins", CRUX_WEBCOMPAT_PLUGINS},
    {"referrer", CRUX_REFERRERS},
    {"screen", CRUX_WEBCOMPAT_SCREEN},
    {"speech-synthesis", CRUX_WEBCOMPAT_SPEECH_SYNTHESIS},
    {"usb-device-serial-number", CRUX_WEBCOMPAT_USB_DEVICE_SERIAL_NUMBER},
    {"user-agent", CRUX_WEBCOMPAT_USER_AGENT},
    {"webgl", CRUX_WEBCOMPAT_WEBGL},
    {"webgl2", CRUX_WEBCOMPAT_WEBGL2},
    {"webgpu", CRUX_WEBCOMPAT_WEBGPU},
    {"websockets-pool", CRUX_WEBCOMPAT_WEB_SOCKETS_POOL},
};

}  // namespace

class WebcompatExceptionsTest : public testing::Test {
 public:
  WebcompatExceptionsTest()
      : testing_profile_manager_(TestingBrowserProcess::GetGlobal()) {
    feature_list_.InitAndEnableFeature(
        webcompat::features::kCruxWebcompatExceptionsService);
  }

  void SetUp() override {
    ASSERT_TRUE(testing_profile_manager_.SetUp());
    profile_ = testing_profile_manager()->CreateTestingProfile("profile");
    testing::Test::SetUp();
  }

  TestingProfileManager* testing_profile_manager() {
    return &testing_profile_manager_;
  }

  TestingProfile* profile() { return profile_.get(); }

 private:
  content::BrowserTaskEnvironment task_environment_;
  TestingProfileManager testing_profile_manager_;
  raw_ptr<TestingProfile> profile_;
  base::test::ScopedFeatureList feature_list_;
};

TEST_F(WebcompatExceptionsTest, RemoteSettingsTest) {
  HostContentSettingsMap* map =
      HostContentSettingsMapFactory::GetForProfile(profile());

  std::unique_ptr<LocalDataFilesService> dummy_local_data_files_service =
      LocalDataFilesServiceFactory(nullptr);

  auto* webcompat_exceptions_service =
      webcompat::WebcompatExceptionsService::CreateInstance(
          dummy_local_data_files_service.get());

  for (const auto& test_case : kTestCases) {
    // Check the default setting
    const auto observed_setting_default =
        map->GetContentSetting(GURL("https://a.test"), GURL(), test_case.type);
    EXPECT_NE(observed_setting_default, CONTENT_SETTING_ALLOW);

    // Create a rule
    const std::string json_string = std::string(R"([{
      "include": [
        "*://a.test/*"
      ],
      "exceptions": [
        ")") + test_case.name + std::string(R"("
      ],
      "issue": "test"
    }])");
    webcompat_exceptions_service->SetRulesForTesting(json_string);

    // Check the remote setting gets used
    const auto observed_setting_remote =
        map->GetContentSetting(GURL("https://a.test"), GURL(), test_case.type);
    EXPECT_EQ(observed_setting_remote, CONTENT_SETTING_ALLOW);

    // Check that the remote setting doesn't leak to another domain
    const auto observed_setting_cross_site =
        map->GetContentSetting(GURL("https://b.test"), GURL(), test_case.type);
    EXPECT_NE(observed_setting_cross_site, CONTENT_SETTING_ALLOW);

    // Check that manual setting can override the remote setting
    crux_shields::SetWebcompatEnabled(map, test_case.type, false,
                                       GURL("https://a.test"), nullptr);
    const auto observed_setting_override1 =
        map->GetContentSetting(GURL("https://a.test"), GURL(), test_case.type);
    EXPECT_EQ(observed_setting_override1, CONTENT_SETTING_BLOCK);

    // Check that manual setting can override the remote setting
    crux_shields::SetWebcompatEnabled(map, test_case.type, true,
                                       GURL("https://b.test"), nullptr);
    const auto observed_setting_override2 =
        map->GetContentSetting(GURL("https://b.test"), GURL(), test_case.type);
    EXPECT_EQ(observed_setting_override2, CONTENT_SETTING_ALLOW);

    // Check that webcompat returns false for non-http URLs.
    bool result = crux_shields::IsWebcompatEnabled(map, test_case.type,
                                                    GURL("file://tmp"));
    EXPECT_FALSE(result);

    // Check that the webcompat setting has been enabled as expected.
    bool result2 = crux_shields::IsWebcompatEnabled(map, test_case.type,
                                                     GURL("https://b.test"));
    EXPECT_TRUE(result2);
  }
}

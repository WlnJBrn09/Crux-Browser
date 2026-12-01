/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#define CRUX_INIT CruxInit();
#include <components/content_settings/core/browser/content_settings_registry.cc>
#undef CRUX_INIT

#include "base/containers/fixed_flat_map.h"
#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/crux_shields/core/common/crux_shields_settings_values.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/content_settings/core/common/content_settings.mojom.h"
#include "net/base/features.h"

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/common/constants.h"
#endif  // BUILDFLAG(ENABLE_PSST)

namespace content_settings {

namespace {
using enum ContentSettingsType;
constexpr auto kSettingsNames =
    base::MakeFixedFlatMap<ContentSettingsType, const char*>({
        {CRUX_WEBCOMPAT_NONE, "crux-webcompat-none"},
        {CRUX_WEBCOMPAT_AUDIO, "crux-webcompat-audio"},
        {CRUX_WEBCOMPAT_CANVAS, "crux-webcompat-canvas"},
        {CRUX_WEBCOMPAT_DEVICE_MEMORY, "crux-webcompat-device-memory"},
        {CRUX_WEBCOMPAT_EVENT_SOURCE_POOL,
         "crux-webcompat-event-source-pool"},
        {CRUX_WEBCOMPAT_FONT, "crux-webcompat-font"},
        {CRUX_WEBCOMPAT_HARDWARE_CONCURRENCY,
         "crux-webcompat-hardware-concurrency"},
        {CRUX_WEBCOMPAT_KEYBOARD, "crux-webcompat-keyboard"},
        {CRUX_WEBCOMPAT_LANGUAGE, "crux-webcompat-language"},
        {CRUX_WEBCOMPAT_MEDIA_DEVICES, "crux-webcompat-media-devices"},
        {CRUX_WEBCOMPAT_PLUGINS, "crux-webcompat-plugins"},
        {CRUX_WEBCOMPAT_SCREEN, "crux-webcompat-screen"},
        {CRUX_WEBCOMPAT_SPEECH_SYNTHESIS, "crux-webcompat-speech-synthesis"},
        {CRUX_WEBCOMPAT_USB_DEVICE_SERIAL_NUMBER,
         "crux-webcompat-usb-device-serial-number"},
        {CRUX_WEBCOMPAT_USER_AGENT, "crux-webcompat-user-agent"},
        {CRUX_WEBCOMPAT_WEBGL, "crux-webcompat-webgl"},
        {CRUX_WEBCOMPAT_WEBGL2, "crux-webcompat-webgl2"},
        {CRUX_WEBCOMPAT_WEBGPU, "crux-webcompat-webgpu"},
        {CRUX_WEBCOMPAT_WEB_SOCKETS_POOL, "crux-webcompat-web-sockets-pool"},
    });
}  // namespace

void ContentSettingsRegistry::CruxInit() {
  Register(ContentSettingsType::CRUX_ADS, crux_shields::kAds,
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::SYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID |
               WebsiteSettingsRegistry::PLATFORM_IOS,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_TRACKERS, crux_shields::kTrackers,
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::SYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID |
               WebsiteSettingsRegistry::PLATFORM_IOS,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_HTTPS_UPGRADE,
           crux_shields::kHTTPSUpgrades, CONTENT_SETTING_ASK,
           WebsiteSettingsInfo::SYNCABLE, /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_ASK, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_HTTP_UPGRADABLE_RESOURCES,
           crux_shields::kHTTPUpgradableResources, CONTENT_SETTING_BLOCK,
           WebsiteSettingsInfo::SYNCABLE, /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_REFERRERS, crux_shields::kReferrers,
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::SYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  /* The default value for CRUX_COOKIES specified during registration isn't
   * important because the GetCookieControlType function identifies the default
   * by looking for a (*,*) pattern and uses the COOKIES value.
   * CRUX_COOKIES is registered with CONTENT_SETTING_ALLOW for consistency with
   * the COOKIES type. */
  Register(
      ContentSettingsType::CRUX_COOKIES, crux_shields::kCookies,
      CONTENT_SETTING_ALLOW, WebsiteSettingsInfo::SYNCABLE,
      /*allowlisted_schemes=*/{kChromeUIScheme, kChromeDevToolsScheme},
      /*valid_settings=*/
      {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
      WebsiteSettingsInfo::REQUESTING_ORIGIN_WITH_TOP_ORIGIN_EXCEPTIONS_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID,
      ContentSettingsInfo::INHERIT_IN_INCOGNITO,
      PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_FINGERPRINTING_V2,
           crux_shields::kFingerprintingV2, CONTENT_SETTING_ASK,
           WebsiteSettingsInfo::SYNCABLE, /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID |
               WebsiteSettingsRegistry::PLATFORM_IOS,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_SHIELDS, crux_shields::kCruxShields,
           CONTENT_SETTING_ALLOW, WebsiteSettingsInfo::SYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID |
               WebsiteSettingsRegistry::PLATFORM_IOS,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_SPEEDREADER, "cruxSpeedreader",
           // CONTENT_SETTING_ASK is used because the default is to defer to
           // the "use when possible" pref which looks at heuristics to
           // determine if the site looks like "readable". This will not
           // actually trigger a permission request
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::SYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Add CONTENT_SETTING_ASK for autoplay
  // Note ASK has been deprecated, only keeping it for
  // DiscardObsoleteAutoplayAsk test case
  content_settings_info_.erase(ContentSettingsType::AUTOPLAY);
  permission_settings_registry_->Unregister(ContentSettingsType::AUTOPLAY);
  website_settings_registry_->Unregister(ContentSettingsType::AUTOPLAY);
  Register(ContentSettingsType::AUTOPLAY, "autoplay", CONTENT_SETTING_ALLOW,
           WebsiteSettingsInfo::UNSYNCABLE, /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Register ethereum default value as Ask.
  Register(ContentSettingsType::CRUX_ETHEREUM, "crux_ethereum",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Register solana default value as Ask.
  Register(ContentSettingsType::CRUX_SOLANA, "crux_solana",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Register cardano default value as Ask.
  Register(ContentSettingsType::CRUX_CARDANO, "crux_cardano",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Register polkadot default value as Ask.
  Register(ContentSettingsType::CRUX_POLKADOT, "crux_polkadot",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  // Register google sign in social media permission default value as Ask.
  // This is INHERIT_IN_INCOGNITO because it sets cookie rules, and cookies
  // are INHERIT_IN_INCOGNITO.
  // See https://github.com/brave/brave-core/pull/15330#discussion_r1049643580
  Register(ContentSettingsType::CRUX_GOOGLE_SIGN_IN, "crux_google_sign_in",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  Register(ContentSettingsType::CRUX_REMEMBER_1P_STORAGE,
           "crux_remember_1p_storage",
           net::features::kCruxForgetFirstPartyStorageByDefault.Get()
               ? CONTENT_SETTING_BLOCK
               : CONTENT_SETTING_ALLOW,
           WebsiteSettingsInfo::UNSYNCABLE, {},
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Register AI chat permission default value as Ask.
  Register(ContentSettingsType::CRUX_OPEN_AI_CHAT, "crux_open_ai_chat",
           CONTENT_SETTING_ASK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK, CONTENT_SETTING_ASK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_ORIGINS_ONLY);

  // Disable background sync by default (brave/brave-browser#4709)
  content_settings_info_.erase(ContentSettingsType::BACKGROUND_SYNC);
  permission_settings_registry_->Unregister(
      ContentSettingsType::BACKGROUND_SYNC);
  website_settings_registry_->Unregister(ContentSettingsType::BACKGROUND_SYNC);
  Register(ContentSettingsType::BACKGROUND_SYNC, "background-sync",
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_schemes=*/{},
           /*valid_settings=*/{CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IN_INCOGNITO,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_ORIGINS_ONLY);

  // Disable WebNFC by default
  content_settings_info_.erase(ContentSettingsType::NFC);
  permission_settings_registry_->Unregister(ContentSettingsType::NFC);
  website_settings_registry_->Unregister(ContentSettingsType::NFC);
  Register(ContentSettingsType::NFC, "nfc-devices", CONTENT_SETTING_BLOCK,
           WebsiteSettingsInfo::UNSYNCABLE, /*allowlisted_primary_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_ASK, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_ORIGINS_ONLY);

  // Disable motion sensors by default (brave/brave-browser#4789)
  content_settings_info_.erase(ContentSettingsType::SENSORS);
  permission_settings_registry_->Unregister(ContentSettingsType::SENSORS);
  website_settings_registry_->Unregister(ContentSettingsType::SENSORS);
  Register(ContentSettingsType::SENSORS, "sensors", CONTENT_SETTING_BLOCK,
           WebsiteSettingsInfo::UNSYNCABLE, /*allowlisted_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_ASK, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::DESKTOP |
               WebsiteSettingsRegistry::PLATFORM_ANDROID,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  // Disable idle detection by default (we used to disable feature flag
  // kIdleDetection, but it went away in cr121).
  content_settings_info_.erase(ContentSettingsType::IDLE_DETECTION);
  permission_settings_registry_->Unregister(
      ContentSettingsType::IDLE_DETECTION);
  website_settings_registry_->Unregister(ContentSettingsType::IDLE_DETECTION);
  Register(ContentSettingsType::IDLE_DETECTION, "idle-detection",
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_primary_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_ASK, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
           WebsiteSettingsRegistry::ALL_PLATFORMS,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_ORIGINS_ONLY);

  // Disable storage access by default (we used to disable feature flag
  // kPermissionStorageAccessAPI, but it went away in cr124).
  content_settings_info_.erase(ContentSettingsType::STORAGE_ACCESS);
  permission_settings_registry_->Unregister(
      ContentSettingsType::STORAGE_ACCESS);
  website_settings_registry_->Unregister(ContentSettingsType::STORAGE_ACCESS);
  Register(ContentSettingsType::STORAGE_ACCESS, "storage-access",
           CONTENT_SETTING_BLOCK, WebsiteSettingsInfo::UNSYNCABLE,
           /*allowlisted_primary_schemes=*/{},
           /*valid_settings=*/
           {CONTENT_SETTING_ALLOW, CONTENT_SETTING_ASK, CONTENT_SETTING_BLOCK},
           WebsiteSettingsInfo::REQUESTING_AND_TOP_SCHEMEFUL_SITE_SCOPE,
           WebsiteSettingsRegistry::ALL_PLATFORMS,
           ContentSettingsInfo::INHERIT_IF_LESS_PERMISSIVE,
           PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);

  for (auto settings_type = ContentSettingsType::CRUX_WEBCOMPAT_NONE;
       settings_type != ContentSettingsType::CRUX_WEBCOMPAT_ALL;
       settings_type = static_cast<ContentSettingsType>(
           static_cast<int32_t>(settings_type) + 1)) {
    const auto match = kSettingsNames.find(settings_type);
    if (match != kSettingsNames.end()) {
      Register(
          settings_type, match->second, CONTENT_SETTING_BLOCK,
          WebsiteSettingsInfo::UNSYNCABLE, /*allowlisted_schemes=*/{},
          /*valid_settings=*/
          {CONTENT_SETTING_ALLOW, CONTENT_SETTING_BLOCK},
          WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
          WebsiteSettingsRegistry::DESKTOP |
              WebsiteSettingsRegistry::PLATFORM_ANDROID,
          ContentSettingsInfo::INHERIT_IN_INCOGNITO,
          PermissionSettingsInfo::EXCEPTIONS_ON_SECURE_AND_INSECURE_ORIGINS);
    }
  }

  website_settings_registry_->Register(
      ContentSettingsType::CRUX_SHIELDS_METADATA,
      crux_shields::kCruxShieldsMetadata, base::Value(),
      WebsiteSettingsInfo::UNSYNCABLE, WebsiteSettingsInfo::NOT_LOSSY,
      WebsiteSettingsInfo::REQUESTING_SCHEMEFUL_SITE_ONLY_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID |
          WebsiteSettingsRegistry::PLATFORM_IOS,
      WebsiteSettingsInfo::DONT_INHERIT_IN_INCOGNITO);

  // Permission embargoes recorded in a regular profile don't apply in its
  // off-the-record profiles, including Tor.
  website_settings_registry_->Unregister(
      ContentSettingsType::PERMISSION_AUTOBLOCKER_DATA);
  website_settings_registry_->Register(
      ContentSettingsType::PERMISSION_AUTOBLOCKER_DATA,
      "permission-autoblocking-data", base::Value(),
      WebsiteSettingsInfo::UNSYNCABLE, WebsiteSettingsInfo::NOT_LOSSY,
      WebsiteSettingsInfo::GENERIC_SINGLE_ORIGIN_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID,
      WebsiteSettingsInfo::DONT_INHERIT_IN_INCOGNITO);

  website_settings_registry_->Register(
      ContentSettingsType::CRUX_COSMETIC_FILTERING,
      crux_shields::kCosmeticFiltering,
      crux_shields::CosmeticFilteringSetting::DefaultValue(),
      WebsiteSettingsInfo::SYNCABLE, WebsiteSettingsInfo::NOT_LOSSY,
      WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID |
          WebsiteSettingsRegistry::PLATFORM_IOS,
      WebsiteSettingsInfo::INHERIT_IN_INCOGNITO);

  website_settings_registry_->Register(
      ContentSettingsType::CRUX_AUTO_SHRED, crux_shields::kCruxAutoShred,
      crux_shields::AutoShredSetting::DefaultValue(),
      WebsiteSettingsInfo::UNSYNCABLE, WebsiteSettingsInfo::NOT_LOSSY,
      WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID |
          WebsiteSettingsRegistry::PLATFORM_IOS,
      WebsiteSettingsInfo::INHERIT_IN_INCOGNITO);

#if BUILDFLAG(ENABLE_PSST)
  website_settings_registry_->Register(
      ContentSettingsType::CRUX_PSST, psst::kCruxPsst, base::Value(),
      WebsiteSettingsInfo::UNSYNCABLE, WebsiteSettingsInfo::NOT_LOSSY,
      WebsiteSettingsInfo::TOP_ORIGIN_ONLY_SCOPE,
      WebsiteSettingsRegistry::DESKTOP |
          WebsiteSettingsRegistry::PLATFORM_ANDROID,
      WebsiteSettingsInfo::DONT_INHERIT_IN_INCOGNITO);
#endif  // BUILDFLAG(ENABLE_PSST)
}

}  // namespace content_settings

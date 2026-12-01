/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/webui/settings/site_settings_helper.h"

#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/content_settings/core/browser/crux_content_settings_pref_provider.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_context_utils.h"
#endif

#include <chrome/browser/ui/webui/settings/site_settings_helper.cc>

namespace site_settings {

bool HasRegisteredGroupName(ContentSettingsType type) {
  if (type == ContentSettingsType::AUTOPLAY) {
    return true;
  }
  if (type == ContentSettingsType::CRUX_GOOGLE_SIGN_IN) {
    return true;
  }
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (type == ContentSettingsType::CRUX_ETHEREUM) {
    return true;
  }
  if (type == ContentSettingsType::CRUX_SOLANA) {
    return true;
  }
  if (type == ContentSettingsType::CRUX_CARDANO) {
    return true;
  }
  if (type == ContentSettingsType::CRUX_POLKADOT) {
    return true;
  }
#endif
  if (type == ContentSettingsType::CRUX_SHIELDS) {
    return true;
  }
  return HasRegisteredGroupName_ChromiumImpl(type);
}

std::vector<ContentSettingsType> GetVisiblePermissionCategories(
    const std::string& origin,
    Profile* profile) {
  auto types = GetVisiblePermissionCategories_ChromiumImpl(origin, profile);

  // Add Crux-specific content settings types
  types.push_back(ContentSettingsType::AUTOPLAY);
  types.push_back(ContentSettingsType::CRUX_GOOGLE_SIGN_IN);
  types.push_back(ContentSettingsType::CRUX_OPEN_AI_CHAT);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Only add Web3-related content settings if wallet is allowed
  if (crux_wallet::IsAllowedForContext(profile)) {
    types.push_back(ContentSettingsType::CRUX_ETHEREUM);
    types.push_back(ContentSettingsType::CRUX_SOLANA);
    types.push_back(ContentSettingsType::CRUX_CARDANO);
  }
#endif

  return types;
}

base::DictValue GetExceptionForPage(
    ContentSettingsType content_type,
    Profile* profile,
    const ContentSettingsPattern& pattern,
    const ContentSettingsPattern& secondary_pattern,
    const std::string& display_name,
    const ContentSetting& setting,
    const SiteSettingSource source,
    const base::Time& expiration,
    bool incognito,
    bool is_embargoed) {
  auto exception = GetExceptionForPage_ChromiumImpl(
      content_type, profile, pattern, secondary_pattern, display_name, setting,
      source, expiration, incognito, is_embargoed);

  // Update the RawSiteException.cruxCookieType declaration in
  // site_settings_prefs_browser_proxy.ts if you want to change or add values.
  constexpr char kCruxCookieType[] = "cruxCookieType";
  constexpr char kShieldsDown[] = "shields down";
  constexpr char kShieldsSettings[] = "shields settings";
  constexpr char kGoogleSignIn[] = "google sign-in";

  if (content_type == ContentSettingsType::COOKIES) {
    auto* map = HostContentSettingsMapFactory::GetForProfile(profile);
    auto* provider = static_cast<content_settings::CruxPrefProvider*>(
        map->GetPrefProvider());
    switch (provider->GetCookieType(pattern, secondary_pattern, setting,
                                    incognito)) {
      case content_settings::CruxPrefProvider::CookieType::kRegularCookie:
        break;
      case content_settings::CruxPrefProvider::CookieType::kShieldsDownCookie:
        exception.Set(kCruxCookieType, kShieldsDown);
        break;
      case content_settings::CruxPrefProvider::CookieType::
          kCustomShieldsCookie:
        exception.Set(kCruxCookieType, kShieldsSettings);
        break;
      case content_settings::CruxPrefProvider::CookieType::kGoogleSignInCookie:
        exception.Set(kCruxCookieType, kGoogleSignIn);
        break;
    }
  }

  return exception;
}

}  // namespace site_settings

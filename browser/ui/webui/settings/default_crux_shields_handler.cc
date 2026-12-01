/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/default_crux_shields_handler.h"

#include <utility>
#include <vector>

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/values.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/browser/webcompat_reporter/webcompat_reporter_service_factory.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/crux_shields_settings_values.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/webcompat_reporter/browser/webcompat_reporter_service.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/cookie_settings_factory.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "components/content_settings/core/browser/cookie_settings.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "content/public/browser/web_ui.h"
#include "url/gurl.h"

using crux_shields::ControlType;
using crux_shields::ControlTypeFromString;
using crux_shields::ControlTypeToString;

DefaultCruxShieldsHandler::DefaultCruxShieldsHandler() = default;
DefaultCruxShieldsHandler::~DefaultCruxShieldsHandler() = default;

void DefaultCruxShieldsHandler::RegisterMessages() {
  profile_ = Profile::FromWebUI(web_ui());
  crux_shields_settings_ =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile_);
  web_ui()->RegisterMessageCallback(
      "isAdControlEnabled",
      base::BindRepeating(&DefaultCruxShieldsHandler::IsAdControlEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setAdControlType",
      base::BindRepeating(&DefaultCruxShieldsHandler::SetAdControlType,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "isFirstPartyCosmeticFilteringEnabled",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::IsFirstPartyCosmeticFilteringEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setCosmeticFilteringControlType",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::SetCosmeticFilteringControlType,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getCookieControlType",
      base::BindRepeating(&DefaultCruxShieldsHandler::GetCookieControlType,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setCookieControlType",
      base::BindRepeating(&DefaultCruxShieldsHandler::SetCookieControlType,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getFingerprintingControlType",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::GetFingerprintingControlType,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setFingerprintingControlType",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::SetFingerprintingControlType,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getFingerprintingBlockEnabled",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::GetFingerprintingBlockEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setFingerprintingBlockEnabled",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::SetFingerprintingBlockEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getHttpsUpgradeControlType",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::GetHttpsUpgradeControlType,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setHttpsUpgradeControlType",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::SetHttpsUpgradeControlType,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getNoScriptControlType",
      base::BindRepeating(&DefaultCruxShieldsHandler::GetNoScriptControlType,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setNoScriptControlType",
      base::BindRepeating(&DefaultCruxShieldsHandler::SetNoScriptControlType,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getForgetFirstPartyStorageEnabled",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::GetForgetFirstPartyStorageEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setForgetFirstPartyStorageEnabled",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::SetForgetFirstPartyStorageEnabled,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setContactInfoSaveFlag",
      base::BindRepeating(&DefaultCruxShieldsHandler::SetContactInfoSaveFlag,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getContactInfo",
      base::BindRepeating(&DefaultCruxShieldsHandler::GetContactInfo,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getHideBlockAllCookieTogle",
      base::BindRepeating(
          &DefaultCruxShieldsHandler::GetHideBlockAllCookieFlag,
          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getAllowElementBlockerInPrivateModeEnabled",
      base::BindRepeating(&DefaultCruxShieldsHandler::
                              GetAllowElementBlockerInPrivateModeEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setAllowElementBlockerInPrivateModeEnabled",
      base::BindRepeating(&DefaultCruxShieldsHandler::
                              SetAllowElementBlockerInPrivateModeEnabled,
                          base::Unretained(this)));

  content_settings_observation_.Observe(
      HostContentSettingsMapFactory::GetForProfile(profile_));
  cookie_settings_observation_.Observe(
      CookieSettingsFactory::GetForProfile(profile_).get());
}

void DefaultCruxShieldsHandler::OnContentSettingChanged(
    const ContentSettingsPattern& primary_pattern,
    const ContentSettingsPattern& secondary_pattern,
    ContentSettingsTypeSet content_type_set) {
  if (!content_type_set.Contains(ContentSettingsType::COOKIES) &&
      !content_type_set.Contains(
          ContentSettingsType::CRUX_COSMETIC_FILTERING) &&
      !content_type_set.Contains(ContentSettingsType::CRUX_TRACKERS) &&
      !content_type_set.Contains(
          ContentSettingsType::CRUX_HTTP_UPGRADABLE_RESOURCES) &&
      !content_type_set.Contains(
          ContentSettingsType::CRUX_FINGERPRINTING_V2) &&
      !content_type_set.Contains(ContentSettingsType::CRUX_SHIELDS) &&
      !content_type_set.Contains(ContentSettingsType::CRUX_HTTPS_UPGRADE) &&
      !content_type_set.Contains(
          ContentSettingsType::CRUX_REMEMBER_1P_STORAGE)) {
    return;
  }

  if (primary_pattern != ContentSettingsPattern::Wildcard() &&
      secondary_pattern != ContentSettingsPattern::Wildcard()) {
    return;
  }

  if (!IsJavascriptAllowed()) {
    return;
  }
  FireWebUIListener("crux-shields-settings-changed");
}

void DefaultCruxShieldsHandler::OnThirdPartyCookieBlockingChanged(
    bool block_third_party_cookies) {
  if (!IsJavascriptAllowed()) {
    return;
  }
  FireWebUIListener("crux-shields-settings-changed");
}

void DefaultCruxShieldsHandler::IsAdControlEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  ControlType setting = crux_shields::GetAdControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(setting == ControlType::BLOCK));
}

void DefaultCruxShieldsHandler::SetAdControlType(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  bool value = args[0].GetBool();

  crux_shields::SetAdControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      value ? ControlType::BLOCK : ControlType::ALLOW, GURL(),
      g_browser_process->local_state());
}

void DefaultCruxShieldsHandler::IsFirstPartyCosmeticFilteringEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  bool enabled = crux_shields::IsFirstPartyCosmeticFilteringEnabled(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(enabled));
}

void DefaultCruxShieldsHandler::SetCosmeticFilteringControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  std::string value = args[0].GetString();

  crux_shields::SetCosmeticFilteringControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      ControlTypeFromString(value), GURL(), g_browser_process->local_state(),
      profile_->GetPrefs());
}

void DefaultCruxShieldsHandler::GetCookieControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  const ControlType setting = crux_shields::GetCookieControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      CookieSettingsFactory::GetForProfile(profile_).get(), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(ControlTypeToString(setting)));
}

void DefaultCruxShieldsHandler::GetHideBlockAllCookieFlag(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  const ControlType setting = crux_shields::GetCookieControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      CookieSettingsFactory::GetForProfile(profile_).get(), GURL());

  const bool block_all_cookies_feature_enabled = base::FeatureList::IsEnabled(
      crux_shields::features::kBlockAllCookiesToggle);

  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(setting != ControlType::BLOCK &&
                                        !block_all_cookies_feature_enabled));
}

void DefaultCruxShieldsHandler::SetCookieControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  std::string value = args[0].GetString();

  crux_shields::SetCookieControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      profile_->GetPrefs(), ControlTypeFromString(value), GURL(),
      g_browser_process->local_state());
}

void DefaultCruxShieldsHandler::GetFingerprintingControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  ControlType setting = crux_shields::GetFingerprintingControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(ControlTypeToString(setting)));
}

void DefaultCruxShieldsHandler::SetFingerprintingControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  std::string value = args[0].GetString();

  crux_shields::SetFingerprintingControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      ControlTypeFromString(value), GURL(), g_browser_process->local_state(),
      profile_->GetPrefs());
}

void DefaultCruxShieldsHandler::GetFingerprintingBlockEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  ControlType setting = crux_shields::GetFingerprintingControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());
  bool result = setting != ControlType::ALLOW;
  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(result));
}

void DefaultCruxShieldsHandler::SetFingerprintingBlockEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  bool value = args[0].GetBool();

  crux_shields::SetFingerprintingControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      value ? ControlType::DEFAULT : ControlType::ALLOW, GURL(),
      g_browser_process->local_state());
}

void DefaultCruxShieldsHandler::GetHttpsUpgradeControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  ControlType setting = crux_shields::GetHttpsUpgradeControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(ControlTypeToString(setting)));
}

void DefaultCruxShieldsHandler::SetHttpsUpgradeControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  std::string value = args[0].GetString();

  crux_shields::SetHttpsUpgradeControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      ControlTypeFromString(value), GURL(), g_browser_process->local_state());
}

void DefaultCruxShieldsHandler::GetNoScriptControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  ControlType setting = crux_shields::GetNoScriptControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_), GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0],
                            base::Value(setting != ControlType::ALLOW));
}

void DefaultCruxShieldsHandler::SetNoScriptControlType(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  bool value = args[0].GetBool();

  crux_shields::SetNoScriptControlType(
      HostContentSettingsMapFactory::GetForProfile(profile_),
      value ? ControlType::BLOCK : ControlType::ALLOW, GURL(),
      g_browser_process->local_state());
}

void DefaultCruxShieldsHandler::SetContactInfoSaveFlag(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  if (!args[0].is_bool()) {
    return;
  }
  bool value = args[0].GetBool();

  auto* webcompat_reporter_service =
      webcompat_reporter::WebcompatReporterServiceFactory::GetServiceForContext(
          profile_);
  if (webcompat_reporter_service) {
    webcompat_reporter_service->SetContactInfoSaveFlag(value);
  }
}

void DefaultCruxShieldsHandler::GetContactInfo(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  AllowJavascript();

  auto* webcompat_reporter_service =
      webcompat_reporter::WebcompatReporterServiceFactory::GetServiceForContext(
          profile_);
  if (!webcompat_reporter_service) {
    base::DictValue params_dict;
    params_dict.Set("contactInfo", "");
    params_dict.Set("contactInfoSaveFlag", false);
    ResolveJavascriptCallback(args[0], std::move(params_dict));
    return;
  }

  webcompat_reporter_service->GetBrowserParams(
      base::BindOnce(&DefaultCruxShieldsHandler::OnGetContactInfo,
                     weak_ptr_factory_.GetWeakPtr(), args[0].Clone()));
}
void DefaultCruxShieldsHandler::OnGetContactInfo(
    base::Value javascript_callback,
    const std::optional<std::string>& contact_info,
    const bool contact_info_save_flag,
    const std::vector<std::string>& components) {
  base::DictValue params_dict;
  params_dict.Set("contactInfo", contact_info.value_or(""));
  params_dict.Set("contactInfoSaveFlag", contact_info_save_flag);
  ResolveJavascriptCallback(javascript_callback, std::move(params_dict));
}

void DefaultCruxShieldsHandler::SetForgetFirstPartyStorageEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  bool value = args[0].GetBool();

  crux_shields_settings_->SetForgetFirstPartyStorageEnabled(value, GURL());
}

void DefaultCruxShieldsHandler::GetForgetFirstPartyStorageEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  const bool result =
      crux_shields_settings_->GetForgetFirstPartyStorageEnabled(GURL());

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(result));
}

void DefaultCruxShieldsHandler::GetAllowElementBlockerInPrivateModeEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);

  bool result = crux_shields::GetAllowElementBlockerInPrivateModeEnabled(
      g_browser_process->local_state());
  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(result));
}

void DefaultCruxShieldsHandler::SetAllowElementBlockerInPrivateModeEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  CHECK(profile_);
  if (!args[0].is_bool()) {
    return;
  }

  crux_shields::SetAllowElementBlockerInPrivateModeEnabled(
      g_browser_process->local_state(), args[0].GetBool());
}

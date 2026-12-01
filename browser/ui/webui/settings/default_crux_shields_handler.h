/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_DEFAULT_CRUX_SHIELDS_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_DEFAULT_CRUX_SHIELDS_HANDLER_H_

#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/memory/raw_ref.h"
#include "base/scoped_observation.h"
#include "chrome/browser/ui/webui/settings/settings_page_ui_handler.h"
#include "components/content_settings/core/browser/content_settings_observer.h"
#include "components/content_settings/core/browser/cookie_settings.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"

namespace crux_shields {
class CruxShieldsSettingsService;
}

class Profile;

class DefaultCruxShieldsHandler
    : public settings::SettingsPageUIHandler,
      public content_settings::Observer,
      public content_settings::CookieSettings::Observer {
 public:
  DefaultCruxShieldsHandler();
  DefaultCruxShieldsHandler(const DefaultCruxShieldsHandler&) = delete;
  DefaultCruxShieldsHandler& operator=(const DefaultCruxShieldsHandler&) =
      delete;
  ~DefaultCruxShieldsHandler() override;

 private:
  // SettingsPageUIHandler overrides:
  void RegisterMessages() override;
  void OnJavascriptAllowed() override {}
  void OnJavascriptDisallowed() override {}

  // content_settings::Observer overrides:
  void OnContentSettingChanged(
      const ContentSettingsPattern& primary_pattern,
      const ContentSettingsPattern& secondary_pattern,
      ContentSettingsTypeSet content_type_set) override;

  // content_settings::CookieSettings::Observer overrides:
  void OnThirdPartyCookieBlockingChanged(
      bool block_third_party_cookies) override;

  void SetAdControlType(const base::ListValue& args);
  void IsAdControlEnabled(const base::ListValue& args);
  void SetCosmeticFilteringControlType(const base::ListValue& args);
  void IsFirstPartyCosmeticFilteringEnabled(const base::ListValue& args);
  void SetCookieControlType(const base::ListValue& args);
  void GetCookieControlType(const base::ListValue& args);
  void GetHideBlockAllCookieFlag(const base::ListValue& args);
  void SetFingerprintingControlType(const base::ListValue& args);
  void GetFingerprintingControlType(const base::ListValue& args);
  void SetFingerprintingBlockEnabled(const base::ListValue& args);
  void GetFingerprintingBlockEnabled(const base::ListValue& args);
  void SetHttpsUpgradeControlType(const base::ListValue& args);
  void GetHttpsUpgradeControlType(const base::ListValue& args);
  void SetNoScriptControlType(const base::ListValue& args);
  void GetNoScriptControlType(const base::ListValue& args);
  void SetForgetFirstPartyStorageEnabled(const base::ListValue& args);
  void GetForgetFirstPartyStorageEnabled(const base::ListValue& args);
  void SetContactInfoSaveFlag(const base::ListValue& args);
  void GetContactInfo(const base::ListValue& args);
  void OnGetContactInfo(base::Value javascript_callback,
                        const std::optional<std::string>& contact_info,
                        const bool contact_info_save_flag,
                        const std::vector<std::string>& components);
  void GetAllowElementBlockerInPrivateModeEnabled(const base::ListValue& args);
  void SetAllowElementBlockerInPrivateModeEnabled(const base::ListValue& args);

  raw_ptr<Profile> profile_ = nullptr;
  raw_ptr<crux_shields::CruxShieldsSettingsService> crux_shields_settings_ =
      nullptr;

  base::ScopedObservation<HostContentSettingsMap, content_settings::Observer>
      content_settings_observation_{this};
  base::ScopedObservation<content_settings::CookieSettings,
                          content_settings::CookieSettings::Observer>
      cookie_settings_observation_{this};
  base::WeakPtrFactory<DefaultCruxShieldsHandler> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_DEFAULT_CRUX_SHIELDS_HANDLER_H_

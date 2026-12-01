// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_MESSAGE_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_MESSAGE_HANDLER_H_

#include <optional>

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_ads/core/browser/service/ads_service.h"
#include "components/prefs/pref_change_registrar.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "mojo/public/cpp/bindings/receiver.h"

class Profile;

namespace base {
class Time;
class DictValue;
}  //  namespace base

namespace content {
class WebUIDataSource;
}

class PrefRegistrySimple;
class PrefService;

// TODO(simonhong): Migrate to crux_new_tab_page.mojom.
// Handles messages to and from the New Tab Page javascript
class CruxNewTabMessageHandler : public content::WebUIMessageHandler,
                                  public bat_ads::mojom::BatAdsObserver {
 public:
  CruxNewTabMessageHandler(Profile* profile, bool was_restored);
  CruxNewTabMessageHandler(const CruxNewTabMessageHandler&) = delete;
  CruxNewTabMessageHandler& operator=(const CruxNewTabMessageHandler&) =
      delete;
  ~CruxNewTabMessageHandler() override;

  static void RegisterLocalStatePrefs(PrefRegistrySimple* local_state);
  static void RecordInitialP3AValues(PrefService* local_state);
  static bool CanPromptCruxTalk();
  static bool CanPromptCruxTalk(base::Time now);
  static CruxNewTabMessageHandler* Create(
      content::WebUIDataSource* html_source,
      Profile* profile,
      bool was_restored);

 private:
  // WebUIMessageHandler implementation.
  void RegisterMessages() override;
  void OnJavascriptAllowed() override;
  void OnJavascriptDisallowed() override;

  void HandleGetPreferences(const base::ListValue& args);
  void HandleGetStats(const base::ListValue& args);
  void HandleGetNewTabAdsData(const base::ListValue& args);
  void HandleSaveNewTabPagePref(const base::ListValue& args);
  void HandleRegisterNewTabPageView(const base::ListValue& args);
  void HandleNewTabTakeoverLogoClicked(const base::ListValue& args);
  void HandleGetWallpaperData(const base::ListValue& args);
  void HandleGetWallpaperDataCallback(base::Value callback_id,
                                      std::optional<base::DictValue> data);
  void HandleCustomizeClicked(const base::ListValue& args);

  void OnStatsChanged();
  void OnPreferencesChanged();

  base::DictValue GetAdsDataDictionary() const;

  // bat_ads::mojom::BatAdsObserver:
  void OnAdRewardsDidChange() override {}
  void OnBrowserUpgradeRequiredToServeAds() override;
  void OnIneligibleWalletToServeAds() override {}
  void OnRemindUser(crux_ads::mojom::ReminderType type) override {}

  PrefChangeRegistrar pref_change_registrar_;
  // Weak pointer.
  raw_ptr<Profile> profile_ = nullptr;

  raw_ptr<crux_ads::AdsService> ads_service_ = nullptr;
  mojo::Receiver<bat_ads::mojom::BatAdsObserver> bat_ads_observer_receiver_{
      this};

  bool was_restored_ = false;

  base::WeakPtrFactory<CruxNewTabMessageHandler> weak_ptr_factory_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_MESSAGE_HANDLER_H_

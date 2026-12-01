// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_CLEAR_BROWSING_DATA_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_CLEAR_BROWSING_DATA_HANDLER_H_

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "chrome/browser/ui/webui/settings/settings_clear_browsing_data_handler.h"
#include "components/prefs/pref_change_registrar.h"

class Profile;

namespace base {
class ListValue;
class Value;
}  // namespace base

namespace settings {

class CruxClearBrowsingDataHandler : public ClearBrowsingDataHandler {
 public:
  CruxClearBrowsingDataHandler(content::WebUI* webui, Profile* profile);
  CruxClearBrowsingDataHandler(const CruxClearBrowsingDataHandler&) = delete;
  CruxClearBrowsingDataHandler& operator=(
      const CruxClearBrowsingDataHandler&) = delete;
  ~CruxClearBrowsingDataHandler() override;

 private:
  friend class TestingCruxClearBrowsingDataHandler;

  // ClearBrowsingDataHandler:
  void RegisterMessages() override;

  void HandleGetCruxRewardsEnabled(const base::ListValue& args);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  void HandleClearCruxAdsData(const base::ListValue& args);
  void OnClearCruxAdsDataComplete(base::Value callback_id, bool success);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

  void OnRewardsEnabledPreferenceChanged();

  raw_ptr<Profile> profile_ = nullptr;

  PrefChangeRegistrar pref_change_registrar_;

#if BUILDFLAG(ENABLE_CRUX_ADS)
  base::WeakPtrFactory<CruxClearBrowsingDataHandler> weak_ptr_factory_{this};
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
};

}  // namespace settings

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_CLEAR_BROWSING_DATA_HANDLER_H_

// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_UPDATE_OBSERVER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_UPDATE_OBSERVER_H_

#include <initializer_list>
#include <string>

#include "base/functional/callback.h"
#include "base/memory/weak_ptr.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "components/prefs/pref_change_registrar.h"

class PrefService;

namespace crux_new_tab_page_refresh {

class TopSitesFacade;

// Listens for changes to profile and system state that must be reflected on the
// new tab page.
class UpdateObserver {
 public:
  enum class Source {
    kBackgrounds,
    kSearch,
    kTopSites,
    kClock,
    kShieldsStats,
#if BUILDFLAG(ENABLE_CRUX_TALK)
    kTalk,
#endif
    kRewards,
    kVPN
  };

  UpdateObserver(PrefService& pref_service, TopSitesFacade* top_sites_facade);
  ~UpdateObserver();

  UpdateObserver(const UpdateObserver&) = delete;
  UpdateObserver& operator=(const UpdateObserver&) = delete;

  void SetCallback(base::RepeatingCallback<void(Source)> callback);

 private:
  void OnUpdate(Source update_source);
  void OnPrefChanged(Source update_source, const std::string& path);
  void AddPrefListener(const std::string& path, Source update_source);
  void AddPrefListener(const std::string& path,
                       std::initializer_list<Source> sources);

  PrefChangeRegistrar pref_change_registrar_;
  base::RepeatingCallback<void(Source)> callback_;
  base::WeakPtrFactory<UpdateObserver> weak_factory_{this};
};

}  // namespace crux_new_tab_page_refresh

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_UPDATE_OBSERVER_H_

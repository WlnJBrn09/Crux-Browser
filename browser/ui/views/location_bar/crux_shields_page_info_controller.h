/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_SHIELDS_PAGE_INFO_CONTROLLER_H_
#define CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_SHIELDS_PAGE_INFO_CONTROLLER_H_

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/crux_shields/crux_shields_tab_helper.h"
#include "content/public/browser/web_contents_observer.h"

class LocationIconView;

// Controller that listens for Crux Shields events for the current active tab
// and opens the Page Info bubble when appropriate.
class CruxShieldsPageInfoController
    : public crux_shields::CruxShieldsTabHelper::Observer,
      public content::WebContentsObserver {
 public:
  explicit CruxShieldsPageInfoController(LocationIconView* location_icon_view);

  CruxShieldsPageInfoController(const CruxShieldsPageInfoController&) =
      delete;
  CruxShieldsPageInfoController& operator=(
      const CruxShieldsPageInfoController&) = delete;

  ~CruxShieldsPageInfoController() override;

  void UpdateWebContents(content::WebContents* web_contents);

  // content::WebContentsObserver:
  void PrimaryPageChanged(content::Page& page) override;

  // crux_shields::CruxShieldsTabHelper::Observer:
  void OnResourcesChanged() override;
  void OnRepeatedReloadsDetected() override;

 private:
  void MaybeShowShieldsIPH();
  void ShowBubbleForRepeatedReloads();

  raw_ref<LocationIconView> location_icon_view_;
  base::WeakPtrFactory<CruxShieldsPageInfoController> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_LOCATION_BAR_CRUX_SHIELDS_PAGE_INFO_CONTROLLER_H_

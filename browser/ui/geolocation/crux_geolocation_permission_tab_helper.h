/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_GEOLOCATION_CRUX_GEOLOCATION_PERMISSION_TAB_HELPER_H_
#define CRUX_BROWSER_UI_GEOLOCATION_CRUX_GEOLOCATION_PERMISSION_TAB_HELPER_H_

#include <memory>

#include "base/functional/callback.h"
#include "crux/components/crux_geolocation_permission/common/crux_geolocation_permission.mojom.h"
#include "chrome/browser/ui/tabs/contents_observing_tab_feature.h"
#include "content/public/browser/render_frame_host_receiver_set.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

namespace tabs {
class TabInterface;
}  // namespace tabs

// Records whether the page asked for high accuracy geolocation, so that the
// permission prompt can tell the user. Owned by CruxTabFeatures.
class CruxGeolocationPermissionTabHelper final
    : public tabs::ContentsObservingTabFeature,
      public geolocation::mojom::CruxGeolocationPermission {
 public:
  DECLARE_USER_DATA(CruxGeolocationPermissionTabHelper);

  static CruxGeolocationPermissionTabHelper* From(tabs::TabInterface* tab);

  explicit CruxGeolocationPermissionTabHelper(tabs::TabInterface& tab);
  ~CruxGeolocationPermissionTabHelper() override;

  static void BindCruxGeolocationPermission(
      mojo::PendingAssociatedReceiver<
          geolocation::mojom::CruxGeolocationPermission> receiver,
      content::RenderFrameHost* rfh);

  // geolocation::mojom::CruxGeolocationPermission overrides:
  void SetEnableHighAccuracy(bool high_accuracy) override;

  bool enable_high_accuracy() const { return enable_high_accuracy_; }

  // Sets a callback that runs, with the value, each time a frame reports
  // whether it asked for high accuracy.
  void SetEnableHighAccuracyCallbackForTesting(
      base::RepeatingCallback<void(bool)> callback);

 private:
  // content::WebContentsObserver overrides:
  void PrimaryPageChanged(content::Page& page) override;

  // tabs::ContentsObservingTabFeature overrides:
  void OnDiscardContents(tabs::TabInterface* tab,
                         content::WebContents* old_contents,
                         content::WebContents* new_contents) override;

  // Bound to the tab's current contents.
  std::unique_ptr<content::RenderFrameHostReceiverSet<
      geolocation::mojom::CruxGeolocationPermission>>
      crux_geolocation_permission_receivers_;

  bool enable_high_accuracy_ = false;

  base::RepeatingCallback<void(bool)>
      enable_high_accuracy_callback_for_testing_;

  ui::ScopedUnownedUserData<CruxGeolocationPermissionTabHelper>
      scoped_unowned_user_data_;
};

#endif  // CRUX_BROWSER_UI_GEOLOCATION_CRUX_GEOLOCATION_PERMISSION_TAB_HELPER_H_

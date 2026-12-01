// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_WIDEVINE_CRUX_DRM_TAB_HELPER_H_
#define CRUX_BROWSER_WIDEVINE_CRUX_DRM_TAB_HELPER_H_

#include <memory>

#include "base/scoped_observation.h"
#include "crux/components/crux_drm/crux_drm.mojom.h"
#include "chrome/browser/ui/tabs/contents_observing_tab_feature.h"
#include "components/component_updater/component_updater_service.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/render_frame_host_receiver_set.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

namespace tabs {
class TabInterface;
}  // namespace tabs

// Reacts to DRM content detected on the renderer side. Owned by
// CruxTabFeatures.
class CruxDrmTabHelper final
    : public tabs::ContentsObservingTabFeature,
      public crux_drm::mojom::CruxDRM,
      public component_updater::ComponentUpdateService::Observer {
 public:
  DECLARE_USER_DATA(CruxDrmTabHelper);

  static CruxDrmTabHelper* From(tabs::TabInterface* tab);

  explicit CruxDrmTabHelper(tabs::TabInterface& tab);
  ~CruxDrmTabHelper() override;

  static void BindCruxDRM(
      mojo::PendingAssociatedReceiver<crux_drm::mojom::CruxDRM> receiver,
      content::RenderFrameHost* rfh);

  bool ShouldShowWidevineOptIn() const;

  // content::WebContentsObserver
  void DidStartNavigation(
      content::NavigationHandle* navigation_handle) override;

  // crux_drm::mojom::CruxDRM
  // Must only be called while a CruxDRM message is being dispatched, as it
  // resolves the sending frame from `crux_drm_receivers_` and forwards to the
  // method below.
  void OnWidevineKeySystemAccessRequest() override;

  // Handles a Widevine key system access request originating from
  // `requesting_frame`. Exposed so that tests can drive this helper without a
  // renderer dispatching a mojo message.
  void OnWidevineKeySystemAccessRequestForFrame(
      content::RenderFrameHost* requesting_frame);

  // component_updater::ComponentUpdateService::Observer
  void OnEvent(const update_client::CrxUpdateItem& item) override;

 private:
  // tabs::ContentsObservingTabFeature
  void OnDiscardContents(tabs::TabInterface* tab,
                         content::WebContents* old_contents,
                         content::WebContents* new_contents) override;

  // Bound to the tab's current contents.
  std::unique_ptr<
      content::RenderFrameHostReceiverSet<crux_drm::mojom::CruxDRM>>
      crux_drm_receivers_;

  // Permission request is done only once during the navigation. If user
  // chooses dismiss/deny, additional request is added again only when new
  // main frame navigation is started.
  bool is_permission_requested_ = false;

  // True if we are notified that a page requested widevine availability.
  bool is_widevine_requested_ = false;

  base::ScopedObservation<component_updater::ComponentUpdateService,
                          component_updater::ComponentUpdateService::Observer>
      observer_{this};

  ui::ScopedUnownedUserData<CruxDrmTabHelper> scoped_unowned_user_data_;
};

#endif  // CRUX_BROWSER_WIDEVINE_CRUX_DRM_TAB_HELPER_H_

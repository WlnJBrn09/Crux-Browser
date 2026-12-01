/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/geolocation/crux_geolocation_permission_tab_helper.h"

#include <utility>

#include "base/check_is_test.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_contents.h"

DEFINE_USER_DATA(CruxGeolocationPermissionTabHelper);

// static
CruxGeolocationPermissionTabHelper* CruxGeolocationPermissionTabHelper::From(
    tabs::TabInterface* tab) {
  return tab ? Get(tab->GetUnownedUserDataHost()) : nullptr;
}

CruxGeolocationPermissionTabHelper::CruxGeolocationPermissionTabHelper(
    tabs::TabInterface& tab)
    : tabs::ContentsObservingTabFeature(tab),
      crux_geolocation_permission_receivers_(
          std::make_unique<content::RenderFrameHostReceiverSet<
              geolocation::mojom::CruxGeolocationPermission>>(
              tab.GetContents(),
              this)),
      scoped_unowned_user_data_(tab.GetUnownedUserDataHost(), *this) {}

CruxGeolocationPermissionTabHelper::~CruxGeolocationPermissionTabHelper() =
    default;

// static
void CruxGeolocationPermissionTabHelper::BindCruxGeolocationPermission(
    mojo::PendingAssociatedReceiver<
        geolocation::mojom::CruxGeolocationPermission> receiver,
    content::RenderFrameHost* rfh) {
  auto* web_contents = content::WebContents::FromRenderFrameHost(rfh);
  if (!web_contents) {
    return;
  }

  auto* tab_helper = CruxGeolocationPermissionTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(web_contents));
  if (!tab_helper) {
    return;
  }
  tab_helper->crux_geolocation_permission_receivers_->Bind(
      rfh, std::move(receiver));
}

void CruxGeolocationPermissionTabHelper::SetEnableHighAccuracy(
    bool enable_high_accuracy) {
  enable_high_accuracy_ = enable_high_accuracy;
  if (enable_high_accuracy_callback_for_testing_) {
    CHECK_IS_TEST();
    enable_high_accuracy_callback_for_testing_.Run(enable_high_accuracy);
  }
}

void CruxGeolocationPermissionTabHelper::
    SetEnableHighAccuracyCallbackForTesting(
        base::RepeatingCallback<void(bool)> callback) {
  enable_high_accuracy_callback_for_testing_ = std::move(callback);
}

void CruxGeolocationPermissionTabHelper::PrimaryPageChanged(
    content::Page& page) {
  enable_high_accuracy_ = false;
}

void CruxGeolocationPermissionTabHelper::OnDiscardContents(
    tabs::TabInterface* tab,
    content::WebContents* old_contents,
    content::WebContents* new_contents) {
  // The receivers and the high accuracy bit belong to the old contents' frames.
  crux_geolocation_permission_receivers_ =
      std::make_unique<content::RenderFrameHostReceiverSet<
          geolocation::mojom::CruxGeolocationPermission>>(new_contents, this);
  enable_high_accuracy_ = false;
  tabs::ContentsObservingTabFeature::OnDiscardContents(tab, old_contents,
                                                       new_contents);
}

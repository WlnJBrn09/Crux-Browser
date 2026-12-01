// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/crux_news/crux_news_controller_delegate_impl.h"

#include "base/check_deref.h"
#include "base/strings/strcat.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#include "chrome/browser/ui/navigator/browser_navigator.h"
#include "chrome/browser/ui/navigator/browser_navigator_params.h"
#include "chrome/browser/ui/side_panel/side_panel_ui.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/base/page_transition_types.h"
#include "url/gurl.h"

namespace crux_news {

CruxNewsControllerDelegateImpl::CruxNewsControllerDelegateImpl(
    Profile* profile)
    : profile_(CHECK_DEREF(profile)) {}

CruxNewsControllerDelegateImpl::~CruxNewsControllerDelegateImpl() = default;

void CruxNewsControllerDelegateImpl::OpenSettings() {
  // The New Tab Page shows the Crux News customize modal when opened with this
  // query param (see the `openSettings` handling in the New Tab Page).
  NavigateParams params(
      &profile_.get(),
      GURL(base::StrCat({kCruxUINewTabURL, "?openSettings=CruxNews"})),
      ui::PAGE_TRANSITION_AUTO_TOPLEVEL);
  params.disposition = ui::mojom::WindowOpenDisposition::kNewForegroundTab;
  Navigate(&params);
}

void CruxNewsControllerDelegateImpl::CloseUI() {
  // Close the side panel hosting the Crux News sidebar. The close button is
  // only shown in the sidebar, so the active side panel is Crux News.
  auto* collection = ProfileBrowserCollection::GetForProfile(&profile_.get());
  if (!collection) {
    return;
  }
  auto* browser = collection->FindTabbedBrowser();
  if (!browser) {
    return;
  }
  if (SidePanelUI* ui = SidePanelUI::From(browser)) {
    ui->Close();
  }
}

}  // namespace crux_news

// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_vpn/vpn_panel_handler.h"

#include <utility>

#include "base/check.h"
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/browser/ui/webui/crux_vpn/vpn_panel_ui.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_constants.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_tabstrip.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#include "chrome/browser/ui/singleton_tabs.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"

namespace {

bool ShouldOpenSingletonTab(crux_vpn::mojom::ManageURLType type) {
  return type == crux_vpn::mojom::ManageURLType::MANAGE ||
         type == crux_vpn::mojom::ManageURLType::PRIVACY ||
         type == crux_vpn::mojom::ManageURLType::ABOUT_SMART_PROXY ||
         type == crux_vpn::mojom::ManageURLType::ABOUT;
}

void ShowSingletonVPNTab(BrowserWindowInterface* browser, const GURL& url) {
  for (auto i = 0; i < browser->GetTabStripModel()->count(); i++) {
    auto* web_contents = browser->GetTabStripModel()->GetWebContentsAt(i);
    const GURL& contents_url = web_contents->GetVisibleURL();
    bool is_equal = contents_url.SchemeIs(url.scheme()) &&
                    contents_url.DomainIs(url.host()) &&
                    contents_url.path() == url.path();
    if (is_equal) {
      browser->GetTabStripModel()->ActivateTabAt(i);
      return;
    }
  }
  chrome::AddTabAt(browser, url, -1, true);
}

}  // namespace

VPNPanelHandler::VPNPanelHandler(
    mojo::PendingReceiver<crux_vpn::mojom::PanelHandler> receiver,
    VPNPanelUI* panel_controller,
    Profile* profile)
    : receiver_(this, std::move(receiver)),
      panel_controller_(panel_controller),
      profile_(profile) {}

VPNPanelHandler::~VPNPanelHandler() = default;

void VPNPanelHandler::ShowUI() {
  auto embedder = panel_controller_->embedder();
  auto* vpn_service =
      crux_vpn::CruxVpnServiceFactory::GetForProfile(profile_);
  CHECK(vpn_service);
  if (embedder) {
    embedder->ShowUI();
    vpn_service->ReloadPurchasedState();
  }
}

void VPNPanelHandler::CloseUI() {
  auto embedder = panel_controller_->embedder();
  if (embedder) {
    embedder->CloseUI();
  }
}

void VPNPanelHandler::OpenVpnUIUrl(
    crux_vpn::mojom::ManageURLType type,
    crux_vpn::mojom::ProductUrlsPtr product_urls) {
  auto* browser =
      ProfileBrowserCollection::GetForProfile(profile_)->GetLastActiveBrowser();
  const auto url =
      crux_vpn::GetManageURLForUIType(type, GURL(product_urls->manage));
  if (ShouldOpenSingletonTab(type)) {
    ShowSingletonVPNTab(browser, url);
  } else {
    chrome::AddTabAt(browser, url, -1, true);
  }
}

void VPNPanelHandler::OpenVpnUI(crux_vpn::mojom::ManageURLType type) {
  auto* vpn_service =
      crux_vpn::CruxVpnServiceFactory::GetForProfile(profile_);
  CHECK(vpn_service);
  vpn_service->GetProductUrls(base::BindOnce(&VPNPanelHandler::OpenVpnUIUrl,
                                             base::Unretained(this), type));
}

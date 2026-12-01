// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_new_tab_page_refresh/vpn_facade.h"

#include "base/types/to_address.h"
#include "crux/components/constants/pref_names.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "components/tabs/public/tab_interface.h"

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/ui/crux_vpn/crux_vpn_controller.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#endif

namespace crux_new_tab_page_refresh {

#if BUILDFLAG(ENABLE_CRUX_VPN)

VPNFacade::VPNFacade(content::WebContents& web_contents,
                     crux_vpn::CruxVpnService* vpn_service)
    : web_contents_(web_contents), vpn_service_(vpn_service) {}

VPNFacade::~VPNFacade() = default;

void VPNFacade::ReloadPurchasedState() {
  if (vpn_service_) {
    vpn_service_->ReloadPurchasedState();
  }
}

void VPNFacade::OpenPanel() {
  if (auto* controller = GetCruxVPNController()) {
    controller->ShowCruxVPNBubble(/* show_select */ true);
  }
}

void VPNFacade::OpenAccountPage(crux_vpn::mojom::ManageURLType url_type) {
  if (auto* controller = GetCruxVPNController()) {
    controller->OpenVPNAccountPage(url_type);
  }
}

void VPNFacade::RecordWidgetUsage() {
  if (vpn_service_) {
    vpn_service_->RecordWidgetUsageMetrics(true);
  }
}

std::optional<std::string> VPNFacade::GetWidgetPrefName() {
  return kNewTabPageShowCruxVPN;
}

CruxVPNController* VPNFacade::GetCruxVPNController() {
  if (auto* tab = tabs::TabInterface::MaybeGetFromContents(
          base::to_address(web_contents_))) {
    return CruxVPNController::From(tab->GetBrowserWindowInterface());
  }

  return nullptr;
}

#endif

}  // namespace crux_new_tab_page_refresh

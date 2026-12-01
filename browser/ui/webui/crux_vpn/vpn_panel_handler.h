// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_VPN_VPN_PANEL_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_VPN_VPN_PANEL_HANDLER_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_web_ui_controller.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace content {
class WebUI;
}  // namespace content

class VPNPanelUI;

class VPNPanelHandler : public crux_vpn::mojom::PanelHandler {
 public:
  using GetWebContentsForTabCallback =
      base::RepeatingCallback<content::WebContents*(int32_t)>;

  VPNPanelHandler(
      mojo::PendingReceiver<crux_vpn::mojom::PanelHandler> receiver,
      VPNPanelUI* panel_controller,
      Profile* profile);

  VPNPanelHandler(const VPNPanelHandler&) = delete;
  VPNPanelHandler& operator=(const VPNPanelHandler&) = delete;
  ~VPNPanelHandler() override;

  // crux_vpn::mojom::PanelHandler:
  void ShowUI() override;
  void CloseUI() override;
  void OpenVpnUI(crux_vpn::mojom::ManageURLType type) override;

 private:
  void OpenVpnUIUrl(crux_vpn::mojom::ManageURLType type,
                    crux_vpn::mojom::ProductUrlsPtr product_urls);
  mojo::Receiver<crux_vpn::mojom::PanelHandler> receiver_;
  raw_ptr<VPNPanelUI> const panel_controller_;
  raw_ptr<Profile> profile_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_VPN_VPN_PANEL_HANDLER_H_

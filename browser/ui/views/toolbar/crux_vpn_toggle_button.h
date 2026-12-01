/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_TOGGLE_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_TOGGLE_BUTTON_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/views/controls/button/toggle_button.h"

namespace crux_vpn {
class CruxVpnService;
}  // namespace crux_vpn

class BrowserWindowInterface;

class CruxVPNToggleButton : public views::ToggleButton,
                             public crux_vpn::CruxVpnServiceObserver {
  METADATA_HEADER(CruxVPNToggleButton, views::ToggleButton)
 public:
  explicit CruxVPNToggleButton(BrowserWindowInterface* browser);
  ~CruxVPNToggleButton() override;

  CruxVPNToggleButton(const CruxVPNToggleButton&) = delete;
  CruxVPNToggleButton& operator=(const CruxVPNToggleButton&) = delete;

 private:
  // CruxVpnServiceObserver overrides:
  void OnConnectionStateChanged(
      crux_vpn::mojom::ConnectionState state) override;

  void OnButtonPressed(const ui::Event& event);
  void UpdateState();

  raw_ptr<BrowserWindowInterface> browser_ = nullptr;
  raw_ptr<crux_vpn::CruxVpnService> service_ = nullptr;
};

#endif  // CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_TOGGLE_BUTTON_H_

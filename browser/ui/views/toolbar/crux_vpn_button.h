/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_BUTTON_H_
#define CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_BUTTON_H_

#include <memory>
#include <optional>
#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"
#include "chrome/browser/ui/views/toolbar/toolbar_button.h"
#include "ui/base/interaction/element_identifier.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/views/controls/button/menu_button_controller.h"

namespace crux_vpn {
class CruxVpnService;
class CruxVpnButtonUnitTest;
}  // namespace crux_vpn

namespace views {
class Border;
}  // namespace views

class BrowserWindowInterface;

class CruxVPNButton : public ToolbarButton,
                       public crux_vpn::CruxVpnServiceObserver {
  METADATA_HEADER(CruxVPNButton, ToolbarButton)
 public:
  DECLARE_CLASS_ELEMENT_IDENTIFIER_VALUE(kCruxVPNButtonElementId);

  explicit CruxVPNButton(BrowserWindowInterface* browser);
  ~CruxVPNButton() override;

  CruxVPNButton(const CruxVPNButton&) = delete;
  CruxVPNButton& operator=(const CruxVPNButton&) = delete;

  // CruxVpnServiceObserver overrides:
  void OnConnectionStateChanged(
      crux_vpn::mojom::ConnectionState state) override;
  void OnPurchasedStateChanged(
      crux_vpn::mojom::PurchasedState state,
      const std::optional<std::string>& description) override;

 private:
  friend class crux_vpn::CruxVpnButtonUnitTest;

  // ToolbarButton overrides:
  void UpdateColorsAndInsets() override;
  std::u16string GetRenderedTooltipText(const gfx::Point& p) const override;
  void OnThemeChanged() override;
  void UpdateIcon() override;

  void SetVpnConnectionStateForTesting(
      crux_vpn::mojom::ConnectionState state) {
    connection_state_for_testing_ = state;
  }
  crux_vpn::mojom::ConnectionState GetVpnConnectionState() const;
  bool IsErrorState() const { return is_error_state_; }
  bool IsConnected() const;
  bool IsConnectError() const;
  bool IsPurchased() const;
  std::unique_ptr<views::Border> GetBorder(SkColor border_color) const;
  void OnButtonPressed(const ui::Event& event);
  void UpdateButtonState();
  SkColor GetIconColor();
  SkColor GetBadgeColor();
  const gfx::VectorIcon& GetBadgeIcon();

  bool is_error_state_ = false;
  bool is_connected_ = false;
  std::optional<crux_vpn::mojom::ConnectionState>
      connection_state_for_testing_;
  raw_ptr<BrowserWindowInterface, DanglingUntriaged> browser_ = nullptr;
  raw_ptr<crux_vpn::CruxVpnService, DanglingUntriaged> service_ = nullptr;
  raw_ptr<views::MenuButtonController> menu_button_controller_ = nullptr;
  base::WeakPtrFactory<CruxVPNButton> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_TOOLBAR_CRUX_VPN_BUTTON_H_

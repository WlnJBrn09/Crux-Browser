/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/toolbar/crux_vpn_toggle_button.h"

#include <utility>

#include "base/check.h"
#include "base/functional/bind.h"
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/color/color_id.h"

using ConnectionState = crux_vpn::mojom::ConnectionState;
using PurchasedState = crux_vpn::mojom::PurchasedState;

CruxVPNToggleButton::CruxVPNToggleButton(BrowserWindowInterface* browser)
    : browser_(browser),
      service_(crux_vpn::CruxVpnServiceFactory::GetForProfile(
          browser_->GetProfile())) {
  CHECK(service_);

  Observe(service_);

  SetCallback(base::BindRepeating(&CruxVPNToggleButton::OnButtonPressed,
                                  base::Unretained(this)));
  UpdateState();

  if (const ui::ColorProvider* provider =
          BrowserView::GetBrowserViewForBrowser(browser_)->GetColorProvider()) {
    SetThumbOnColor(provider->GetColor(ui::kColorToggleButtonThumbOn));
    SetThumbOffColor(provider->GetColor(ui::kColorToggleButtonThumbOff));
    SetTrackOnColor(provider->GetColor(ui::kColorToggleButtonTrackOn));
    SetTrackOffColor(provider->GetColor(ui::kColorToggleButtonTrackOff));
  }

  // TODO(simonhong): Re-visit this name.
  SetAccessibleName(
      l10n_util::GetStringUTF16(IDS_CRUX_VPN_TOGGLE_MENU_ITEM_TEXT));
}

CruxVPNToggleButton::~CruxVPNToggleButton() = default;

void CruxVPNToggleButton::OnConnectionStateChanged(ConnectionState state) {
  UpdateState();
}

void CruxVPNToggleButton::OnButtonPressed(const ui::Event& event) {
  service_->ToggleConnection();
}

void CruxVPNToggleButton::UpdateState() {
  const auto state = service_->GetConnectionState();
  bool is_on = (state == ConnectionState::CONNECTING ||
                state == ConnectionState::CONNECTED);
  SetIsOn(is_on);
}

BEGIN_METADATA(CruxVPNToggleButton)
END_METADATA

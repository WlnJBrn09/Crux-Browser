/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_VPN_CRUX_VPN_CONTROLLER_H_
#define CRUX_BROWSER_UI_CRUX_VPN_CRUX_VPN_CONTROLLER_H_

#include <memory>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#include "components/prefs/pref_change_registrar.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

class BrowserWindowInterface;
class WebUIBubbleManager;

namespace views {
class View;
}  // namespace views

class CruxVPNController {
 public:
  DECLARE_USER_DATA(CruxVPNController);

  explicit CruxVPNController(BrowserWindowInterface& browser);
  ~CruxVPNController();
  CruxVPNController(const CruxVPNController&) = delete;
  CruxVPNController& operator=(const CruxVPNController&) = delete;

  // Returns the instance owned by `browser`, or nullptr.
  static CruxVPNController* From(BrowserWindowInterface* browser);

  // Toggles the VPN panel. Pass true to `show_select` to open it on the server
  // selection.
  void ShowCruxVPNBubble(bool show_select = false);
  void OpenVPNAccountPage(crux_vpn::mojom::ManageURLType type);

  views::View* GetAnchorViewForTesting() { return GetAnchorView(); }

 private:
  // The VPN toolbar button while it is shown, otherwise the app menu button.
  views::View* GetAnchorView();

  // The bubble manager keeps the anchor it was shown from, so it is recreated
  // when the anchor changes.
  void ResetBubbleManager();

  const raw_ref<BrowserWindowInterface> browser_;
  PrefChangeRegistrar pref_change_registrar_;
  std::unique_ptr<WebUIBubbleManager> webui_bubble_manager_;
  ui::ScopedUnownedUserData<CruxVPNController> scoped_unowned_user_data_;
};

#endif  // CRUX_BROWSER_UI_CRUX_VPN_CRUX_VPN_CONTROLLER_H_

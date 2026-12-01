/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_VPN_CRUX_VPN_DNS_SETTINGS_NOTIFICIATION_DIALOG_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_VPN_CRUX_VPN_DNS_SETTINGS_NOTIFICIATION_DIALOG_VIEW_H_

#include "ui/views/window/dialog_delegate.h"

class BrowserWindowInterface;
class PrefService;

namespace views {
class Checkbox;
}

namespace crux_vpn {

class CruxVpnDnsSettingsNotificiationDialogView
    : public views::DialogDelegateView {
  METADATA_HEADER(CruxVpnDnsSettingsNotificiationDialogView,
                  views::DialogDelegateView)
 public:
  static void Show(BrowserWindowInterface* browser);

  CruxVpnDnsSettingsNotificiationDialogView(
      const CruxVpnDnsSettingsNotificiationDialogView&) = delete;
  CruxVpnDnsSettingsNotificiationDialogView& operator=(
      const CruxVpnDnsSettingsNotificiationDialogView&) = delete;

 private:
  explicit CruxVpnDnsSettingsNotificiationDialogView(
      BrowserWindowInterface* browser);
  ~CruxVpnDnsSettingsNotificiationDialogView() override;

  void OnAccept();
  void OnClosing();

  void OnLearnMoreLinkClicked();

  // views::DialogDelegate overrides:
  ui::mojom::ModalType GetModalType() const override;
  bool ShouldShowCloseButton() const override;
  bool ShouldShowWindowTitle() const override;

  bool close_window_ = true;
  raw_ptr<BrowserWindowInterface> browser_ = nullptr;
  raw_ptr<PrefService> prefs_ = nullptr;
  raw_ptr<views::Checkbox> dont_ask_again_checkbox_ = nullptr;
};

}  // namespace crux_vpn

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_VPN_CRUX_VPN_DNS_SETTINGS_NOTIFICIATION_DIALOG_VIEW_H_

// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PANEL_WALLET_PANEL_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PANEL_WALLET_PANEL_HANDLER_H_

#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_web_ui_controller.h"
#include "content/public/browser/web_contents_observer.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote_set.h"

class WalletPanelHandler : public crux_wallet::mojom::PanelHandler,
                           public content::WebContentsObserver {
 public:
  using PanelCloseOnDeactivationCallback = base::RepeatingCallback<void(bool)>;
  WalletPanelHandler(
      mojo::PendingReceiver<crux_wallet::mojom::PanelHandler> receiver,
      TopChromeWebUIController* webui_controller,
      content::WebContents* active_web_contents);

  WalletPanelHandler(const WalletPanelHandler&) = delete;
  WalletPanelHandler& operator=(const WalletPanelHandler&) = delete;
  ~WalletPanelHandler() override;

  // crux_wallet::mojom::PanelHandler:
  void AddObserver(
      mojo::PendingRemote<crux_wallet::mojom::PanelHandlerObserver> observer)
      override;
  void GetActivePanelOrigin(GetActivePanelOriginCallback callback) override;
  void ShowUI() override;
  void CloseUI() override;
  void CloseSidePanel() override;
  void ConnectToSite(
      const std::vector<std::string>& accounts,
      crux_wallet::mojom::PermissionLifetimeOption option) override;
  void CancelConnectToSite() override;
  void Focus() override;
  void RequestPermission(crux_wallet::mojom::AccountIdPtr account_id,
                         RequestPermissionCallback callback) override;

 private:
  // content::WebContentsObserver:
  void PrimaryPageChanged(content::Page& page) override;

  mojo::Receiver<crux_wallet::mojom::PanelHandler> receiver_;
  const raw_ptr<TopChromeWebUIController> webui_controller_;
  mojo::RemoteSet<crux_wallet::mojom::PanelHandlerObserver> observers_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PANEL_WALLET_PANEL_HANDLER_H_

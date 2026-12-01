/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PAGE_WALLET_PAGE_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PAGE_WALLET_PAGE_HANDLER_H_

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace content {
class WebUIController;
}
class GURL;
class Profile;

namespace crux_wallet {

class WalletPageHandler : public mojom::PageHandler {
 public:
  WalletPageHandler(mojo::PendingReceiver<mojom::PageHandler> receiver,
                    Profile* profile,
                    content::WebUIController& webui_controller);

  WalletPageHandler(const WalletPageHandler&) = delete;
  WalletPageHandler& operator=(const WalletPageHandler&) = delete;
  ~WalletPageHandler() override;

  void ShowApprovePanelUI() override;
  void ShowWalletBackupUI() override;
  void UnlockWalletUI() override;
  void ShowOnboarding(bool is_new_wallet) override;
  void OpenWalletHome() override;
  void ScanQRCode(ScanQRCodeCallback callback) override;
  void OpenTab(const GURL& url) override;

 private:
  raw_ptr<Profile> profile_ = nullptr;  // NOT OWNED
  mojo::Receiver<mojom::PageHandler> receiver_;
  const raw_ref<content::WebUIController> webui_controller_;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_WALLET_WALLET_PAGE_WALLET_PAGE_HANDLER_H_

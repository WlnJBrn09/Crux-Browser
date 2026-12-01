/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <utility>

#include "base/notreached.h"
#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"
#include "crux/browser/ui/webui/crux_wallet/wallet_page/wallet_page_handler.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_controller.h"

namespace crux_wallet {

WalletPageHandler::WalletPageHandler(
    mojo::PendingReceiver<crux_wallet::mojom::PageHandler> receiver,
    Profile* profile,
    content::WebUIController& webui_controller)
    : profile_(profile),
      receiver_(this, std::move(receiver)),
      webui_controller_(webui_controller) {}

WalletPageHandler::~WalletPageHandler() = default;

void WalletPageHandler::ShowApprovePanelUI() {
  CruxWalletTabHelper::From(tabs::TabInterface::MaybeGetFromContents(
                                 webui_controller_->web_ui()->GetWebContents()))
      ->ShowApproveWalletBubble();
}

void WalletPageHandler::ShowWalletBackupUI() {
  NOTREACHED();
}

void WalletPageHandler::UnlockWalletUI() {
  NOTREACHED();
}

void WalletPageHandler::ShowOnboarding(bool is_new_wallet) {
  // iOS/Mobile only
  NOTREACHED();
}

void WalletPageHandler::OpenWalletHome() {
  // iOS/Mobile only
  NOTREACHED();
}

void WalletPageHandler::ScanQRCode(ScanQRCodeCallback callback) {
  // iOS/Mobile only
  NOTREACHED();
}

void WalletPageHandler::OpenTab(const GURL& url) {
  // iOS/Mobile only, desktop uses chrome.tabs.
  NOTREACHED();
}

}  // namespace crux_wallet

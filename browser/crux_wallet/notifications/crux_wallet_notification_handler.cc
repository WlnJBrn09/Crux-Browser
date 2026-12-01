/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/notifications/crux_wallet_notification_handler.h"

#include <optional>

#include "crux/browser/ui/crux_pages.h"
#include "build/build_config.h"
#include "chrome/browser/notifications/notification_display_service.h"
#include "chrome/browser/notifications/notification_display_service_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface_iterator.h"
#include "url/gurl.h"

namespace crux_wallet {

CruxWalletNotificationHandler::CruxWalletNotificationHandler(Profile& profile)
    : profile_(profile) {}

CruxWalletNotificationHandler::~CruxWalletNotificationHandler() = default;

void CruxWalletNotificationHandler::OnClick(
    Profile* profile,
    const GURL& origin,
    const std::string& notification_id,
    const std::optional<int>& action_index,
    const std::optional<std::u16string>& reply,
    base::OnceClosure completed_closure) {
  BrowserWindowInterface* browser = nullptr;
  ForEachCurrentBrowserWindowInterfaceOrderedByActivation(
      [profile, &browser](BrowserWindowInterface* bwi) {
        if (bwi->GetProfile() == profile) {
          browser = bwi;
          return false;
        }
        return true;
      });

  if (browser) {
    crux::ShowCruxWalletTxNotificationUrl(browser, origin);
  }

  std::move(completed_closure).Run();
}

}  // namespace crux_wallet

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_NOTIFICATIONS_CRUX_WALLET_NOTIFICATION_HANDLER_H_
#define CRUX_BROWSER_CRUX_WALLET_NOTIFICATIONS_CRUX_WALLET_NOTIFICATION_HANDLER_H_

#include <optional>
#include <string>

#include "base/functional/callback_forward.h"
#include "base/memory/raw_ref.h"
#include "chrome/browser/notifications/notification_handler.h"

class GURL;
class Profile;

namespace crux_wallet {

class CruxWalletNotificationHandler : public NotificationHandler {
 public:
  explicit CruxWalletNotificationHandler(Profile& profile);

  CruxWalletNotificationHandler(const CruxWalletNotificationHandler&) =
      delete;
  CruxWalletNotificationHandler& operator=(
      const CruxWalletNotificationHandler&) = delete;
  CruxWalletNotificationHandler(CruxWalletNotificationHandler&&) = delete;
  CruxWalletNotificationHandler& operator=(CruxWalletNotificationHandler&&) =
      delete;

  ~CruxWalletNotificationHandler() override;

  // NotificationHandler:
  void OnClick(Profile* profile,
               const GURL& origin,
               const std::string& notification_id,
               const std::optional<int>& action_index,
               const std::optional<std::u16string>& reply,
               base::OnceClosure completed_closure) override;

 private:
  const raw_ref<Profile> profile_;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_NOTIFICATIONS_CRUX_WALLET_NOTIFICATION_HANDLER_H_

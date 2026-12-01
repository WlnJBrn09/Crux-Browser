/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/notifications/notification_display_service_impl.h"

#include <memory>

#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/notifications/ads_notification_handler.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET) && !BUILDFLAG(IS_ANDROID)
#include "crux/browser/crux_wallet/notifications/crux_wallet_notification_handler.h"
#endif

namespace {

void AddCruxNotificationHandlers(NotificationDisplayServiceImpl& service,
                                  Profile& profile) {
#if BUILDFLAG(ENABLE_CRUX_ADS)
  service.AddNotificationHandler(
      NotificationHandler::Type::CRUX_ADS,
      std::make_unique<crux_ads::AdsNotificationHandler>(profile));
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET) && !BUILDFLAG(IS_ANDROID)
  service.AddNotificationHandler(
      NotificationHandler::Type::CRUX_WALLET,
      std::make_unique<crux_wallet::CruxWalletNotificationHandler>(profile));
#endif
}

}  // namespace

#include <chrome/browser/notifications/notification_display_service_impl.cc>

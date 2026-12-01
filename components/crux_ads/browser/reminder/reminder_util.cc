/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/browser/reminder/reminder_util.h"

#include <string_view>

#include "base/notreached.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "components/grit/crux_components_strings.h"
#include "ui/base/l10n/l10n_util.h"

namespace crux_ads {

namespace {

constexpr std::string_view kReminderNotificationAdPlacementId =
    "e64373ac-2ca5-4f6b-b497-1f1d7ccd40c8";
constexpr std::string_view kReminderNotificationAdTargetUrl =
    "https://support.brave.app/hc/en-us/articles/14648356808845";

ReminderInfo CreateClickedSameAdMultipleTimesReminder() {
  return {std::string(kReminderNotificationAdPlacementId),
          l10n_util::GetStringUTF16(
              IDS_CRUX_ADS_NOTIFICATION_CLICKED_SAME_AD_MULTIPLE_TIMES_TITLE),
          l10n_util::GetStringUTF16(
              IDS_CRUX_ADS_NOTIFICATION_CLICKED_SAME_AD_MULTIPLE_TIMES_BODY),
          std::string(kReminderNotificationAdTargetUrl)};
}

ReminderInfo CreateExternalWalletConnectedReminder() {
  return {std::string(kReminderNotificationAdPlacementId),
          l10n_util::GetStringUTF16(
              IDS_CRUX_ADS_NOTIFICATION_EXTERNAL_WALLET_CONNECTED_TITLE),
          l10n_util::GetStringUTF16(
              IDS_CRUX_ADS_NOTIFICATION_EXTERNAL_WALLET_CONNECTED_BODY),
          std::string(kReminderNotificationAdTargetUrl)};
}

}  // namespace

ReminderInfo CreateReminder(mojom::ReminderType mojom_reminder_type) {
  switch (mojom_reminder_type) {
    case mojom::ReminderType::kClickedSameAdMultipleTimes: {
      return CreateClickedSameAdMultipleTimesReminder();
    }

    case mojom::ReminderType::kExternalWalletConnected: {
      return CreateExternalWalletConnectedReminder();
    }
  }

  NOTREACHED() << "Unexpected value for mojom::ReminderType: "
               << mojom_reminder_type;
}

}  // namespace crux_ads

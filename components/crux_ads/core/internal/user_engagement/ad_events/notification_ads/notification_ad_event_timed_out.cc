/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/notification_ads/notification_ad_event_timed_out.h"

#include <utility>

#include "crux/components/crux_ads/core/public/ad_units/notification_ad/notification_ad_info.h"

namespace crux_ads {

void NotificationAdEventTimedOut::FireEvent(const NotificationAdInfo& /*ad*/,
                                            ResultCallback callback) {
  std::move(callback).Run(/*success=*/true);
}

}  // namespace crux_ads

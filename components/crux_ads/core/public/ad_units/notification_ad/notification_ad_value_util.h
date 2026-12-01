/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_VALUE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_VALUE_UTIL_H_

#include "base/containers/circular_deque.h"
#include "base/values.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

struct NotificationAdInfo;

base::DictValue NotificationAdToDict(const NotificationAdInfo& ad);
base::ListValue NotificationAdsToList(
    const base::circular_deque<NotificationAdInfo>& ads);

NotificationAdInfo NotificationAdFromDict(const base::DictValue& dict);
base::circular_deque<NotificationAdInfo> NotificationAdsFromList(
    const base::ListValue& list);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_AD_UNITS_NOTIFICATION_AD_NOTIFICATION_AD_VALUE_UTIL_H_

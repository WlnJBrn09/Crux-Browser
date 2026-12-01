/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_DATABASE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_DATABASE_UTIL_H_

#include "crux/components/crux_ads/core/public/history/ad_history_item_info.h"

namespace crux_ads::database {

void PurgeExpiredAdHistory();

void SaveAdHistory(const AdHistoryList& ad_history);

}  // namespace crux_ads::database

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_DATABASE_UTIL_H_

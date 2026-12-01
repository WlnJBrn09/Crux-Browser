/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_VALUE_UTIL_INTERNAL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_VALUE_UTIL_INTERNAL_H_

namespace base {
class DictValue;
}  // namespace base

namespace crux_ads {

struct AdHistoryItemInfo;

void ParseCreatedAt(const base::DictValue& dict,
                    AdHistoryItemInfo& ad_history_item);

void ParseAdContent(const base::DictValue& dict,
                    AdHistoryItemInfo& ad_history_item);

void ParseSegmentContent(const base::DictValue& dict,
                         AdHistoryItemInfo& ad_history_item);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_AD_HISTORY_VALUE_UTIL_INTERNAL_H_

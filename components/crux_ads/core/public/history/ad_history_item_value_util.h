/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_ITEM_VALUE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_ITEM_VALUE_UTIL_H_

#include "base/values.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

struct AdHistoryItemInfo;

AdHistoryItemInfo AdHistoryItemFromDict(const base::DictValue& dict);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_HISTORY_AD_HISTORY_ITEM_VALUE_UTIL_H_

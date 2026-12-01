/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_BEHAVIORAL_PURCHASE_INTENT_RESOURCE_PURCHASE_INTENT_SIGNAL_HISTORY_DATABASE_TABLE_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_BEHAVIORAL_PURCHASE_INTENT_RESOURCE_PURCHASE_INTENT_SIGNAL_HISTORY_DATABASE_TABLE_TEST_UTIL_H_

#include "crux/components/crux_ads/core/internal/targeting/behavioral/purchase_intent/resource/purchase_intent_signal_history_database_table.h"

namespace crux_ads::test {

void GetAll(database::table::GetPurchaseIntentSignalHistoryCallback callback);

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_TARGETING_BEHAVIORAL_PURCHASE_INTENT_RESOURCE_PURCHASE_INTENT_SIGNAL_HISTORY_DATABASE_TABLE_TEST_UTIL_H_

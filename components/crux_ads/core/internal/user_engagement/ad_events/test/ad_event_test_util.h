/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_TEST_AD_EVENT_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_TEST_AD_EVENT_TEST_UTIL_H_

#include <cstddef>
#include <vector>

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

struct AdInfo;

namespace test {

void RecordAdEvent(const AdInfo& ad,
                   mojom::ConfirmationType mojom_confirmation_type);

void RecordAdEvents(
    const AdInfo& ad,
    const std::vector<mojom::ConfirmationType>& mojom_confirmation_types);

void RecordAdEvents(const AdInfo& ad,
                    mojom::ConfirmationType mojom_confirmation_type,
                    size_t count);

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_TEST_AD_EVENT_TEST_UTIL_H_

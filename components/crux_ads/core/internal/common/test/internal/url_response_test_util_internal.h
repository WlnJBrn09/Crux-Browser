/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_URL_RESPONSE_TEST_UTIL_INTERNAL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_URL_RESPONSE_TEST_UTIL_INTERNAL_H_

#include <optional>

#include "crux/components/crux_ads/core/internal/common/test/mock_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads::test {

std::optional<mojom::UrlResponseInfo> GetNextUrlResponseForRequest(
    const mojom::UrlRequestInfoPtr& mojom_url_request,
    const URLResponseMap& url_responses);

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_TEST_INTERNAL_URL_RESPONSE_TEST_UTIL_INTERNAL_H_

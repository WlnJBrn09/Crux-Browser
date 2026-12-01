/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_NETWORK_UTIL_H_
#define CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_NETWORK_UTIL_H_

#include <memory>
#include <string>

#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"
#include "net/test/embedded_test_server/http_request.h"
#include "net/test/embedded_test_server/http_response.h"

namespace crux_rewards::test_util {

std::unique_ptr<net::test_server::HttpResponse> HandleRequest(
    const net::test_server::HttpRequest& request);

std::string GetUpholdCapabilities();

std::string GetUpholdUser();

std::string GetUpholdCard(const std::string& balance,
                          const std::string& address);

std::string GetOrderCreateResponse(mojom::SKUOrderPtr sku_order);

}  // namespace crux_rewards::test_util

#endif  // CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_NETWORK_UTIL_H_

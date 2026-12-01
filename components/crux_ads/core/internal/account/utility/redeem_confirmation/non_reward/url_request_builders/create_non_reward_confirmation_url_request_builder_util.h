/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_UTIL_H_

#include <string>

namespace crux_ads {

std::string BuildCreateNonRewardConfirmationUrlPath(
    const std::string& transaction_id);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_UTILITY_REDEEM_CONFIRMATION_NON_REWARD_URL_REQUEST_BUILDERS_CREATE_NON_REWARD_CONFIRMATION_URL_REQUEST_BUILDER_UTIL_H_

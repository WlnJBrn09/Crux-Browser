/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/page_land_user_data.h"

#include <string_view>

#include "crux/components/crux_ads/core/internal/common/net/http/http_status_code_util.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"

namespace crux_ads {

namespace {

constexpr std::string_view kHttpResponseStatusKey = "httpResponseStatus";
constexpr char kNonsensicalHttpStatusCode[] = "---";

}  // namespace

base::DictValue BuildPageLandUserData(int http_status_code) {
  if (!UserHasJoinedCruxRewards()) {
    return {};
  }

  return base::DictValue().Set(kHttpResponseStatusKey,
                               HttpStatusCodeToString(http_status_code)
                                   .value_or(kNonsensicalHttpStatusCode));
}

}  // namespace crux_ads

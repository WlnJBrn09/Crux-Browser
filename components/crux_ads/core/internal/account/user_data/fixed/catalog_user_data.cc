/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_data/fixed/catalog_user_data.h"

#include <string_view>

#include "crux/components/crux_ads/core/internal/catalog/catalog_util.h"
#include "crux/components/crux_ads/core/internal/settings/settings.h"

namespace crux_ads {

namespace {

constexpr std::string_view kCatalogKey = "catalog";
constexpr std::string_view kIdKey = "id";

}  // namespace

base::DictValue BuildCatalogUserData() {
  if (!UserHasJoinedCruxRewards()) {
    return {};
  }

  return base::DictValue().Set(
      kCatalogKey,
      base::ListValue().Append(base::DictValue().Set(kIdKey, GetCatalogId())));
}

}  // namespace crux_ads

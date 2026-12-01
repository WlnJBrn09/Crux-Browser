/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/deposits/deposit_builder.h"

#include "base/check.h"
#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/account/deposits/deposit_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

DepositInfo FromMojomBuildDeposit(
    const mojom::CreativeSearchResultAdInfoPtr& mojom_creative_ad) {
  CHECK(mojom_creative_ad);

  return DepositInfo{
      .creative_instance_id = mojom_creative_ad->creative_instance_id,
      .value = mojom_creative_ad->value,
      .expire_at = base::Time::Now() + base::Hours(1),
  };
}

}  // namespace crux_ads

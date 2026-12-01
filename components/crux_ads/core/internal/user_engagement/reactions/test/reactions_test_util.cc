/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/reactions/test/reactions_test_util.h"

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads::test {

mojom::ReactionInfoPtr BuildReaction(mojom::AdType mojom_ad_type) {
  mojom::ReactionInfoPtr mojom_reaction = mojom::ReactionInfo::New();

  mojom_reaction->mojom_ad_type = mojom_ad_type;
  mojom_reaction->creative_instance_id = kCreativeInstanceId;
  mojom_reaction->creative_set_id = kCreativeSetId;
  mojom_reaction->campaign_id = kCampaignId;
  mojom_reaction->advertiser_id = kAdvertiserId;
  mojom_reaction->segment = kSegment;

  return mojom_reaction;
}

}  // namespace crux_ads::test

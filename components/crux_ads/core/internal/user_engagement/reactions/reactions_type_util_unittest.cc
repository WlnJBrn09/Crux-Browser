/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/user_engagement/reactions/reactions_type_util.h"

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsReactionsTypeUtilTest : public test::TestBase {};

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleLikedReactionTypeFromNeutralToLiked) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kLiked,
            ToggleLikedReactionType(mojom::ReactionType::kNeutral));
}

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleLikedReactionTypeFromLikedToNeutral) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kNeutral,
            ToggleLikedReactionType(mojom::ReactionType::kLiked));
}

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleLikedReactionTypeFromDislikedToLiked) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kLiked,
            ToggleLikedReactionType(mojom::ReactionType::kDisliked));
}

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleDislikedReactionTypeFromNeutralToDisliked) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kDisliked,
            ToggleDislikedReactionType(mojom::ReactionType::kNeutral));
}

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleDislikedReactionTypeFromDislikedToNeutral) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kNeutral,
            ToggleDislikedReactionType(mojom::ReactionType::kDisliked));
}

TEST_F(CruxAdsReactionsTypeUtilTest,
       ToggleDislikedReactionTypeFromLikedToDisliked) {
  // Act & Assert
  EXPECT_EQ(mojom::ReactionType::kDisliked,
            ToggleDislikedReactionType(mojom::ReactionType::kLiked));
}

}  // namespace crux_ads

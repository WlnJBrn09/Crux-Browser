/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/segments/top_user_model_segments_util.h"

#include <cstddef>

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/segments/segment_types.h"
#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/intent/intent_user_model_info.h"
#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/interest/interest_user_model_info.h"
#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/latent_interest/latent_interest_user_model_info.h"
#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/user_model_info.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {

constexpr size_t kTopSegmentsMaxCount = 2;

UserModelInfo BuildUserModel() {
  return UserModelInfo{
      IntentUserModelInfo{SegmentList{"intent_1_parent-child",
                                      "intent_2_parent-child",
                                      "intent_3_parent-child"}},
      LatentInterestUserModelInfo{SegmentList{
          "latent_interest_1_parent-child", "latent_interest_2_parent-child",
          "latent_interest_3_parent-child"}},
      InterestUserModelInfo{SegmentList{"interest_1_parent-child",
                                        "interest_2_parent-child",
                                        "interest_3_parent-child"}}};
}

}  // namespace

class CruxAdsTopUserModelSegmentsUtilTest : public test::TestBase {};

TEST_F(CruxAdsTopUserModelSegmentsUtilTest, GetTopChildSegments) {
  // Arrange
  const UserModelInfo user_model = BuildUserModel();

  // Act
  const SegmentList top_segments =
      GetTopSegments(user_model, kTopSegmentsMaxCount, /*parent_only=*/false);

  // Assert
  const SegmentList expected_top_segments = {
      "intent_1_parent-child",          "intent_2_parent-child",
      "latent_interest_1_parent-child", "latent_interest_2_parent-child",
      "interest_1_parent-child",        "interest_2_parent-child"};
  EXPECT_EQ(expected_top_segments, top_segments);
}

TEST_F(CruxAdsTopUserModelSegmentsUtilTest, GetTopChildSegmentsIfEmpty) {
  EXPECT_THAT(GetTopSegments(/*user_model=*/{}, kTopSegmentsMaxCount,
                             /*parent_only=*/false),
              ::testing::IsEmpty());
}

TEST_F(CruxAdsTopUserModelSegmentsUtilTest, GetTopParentSegmentsIfEmpty) {
  EXPECT_THAT(GetTopSegments(/*user_model=*/{}, kTopSegmentsMaxCount,
                             /*parent_only=*/true),
              ::testing::IsEmpty());
}

TEST_F(CruxAdsTopUserModelSegmentsUtilTest, GetTopParentSegments) {
  // Arrange
  const UserModelInfo user_model = BuildUserModel();

  // Act
  const SegmentList top_segments =
      GetTopSegments(user_model, kTopSegmentsMaxCount, /*parent_only=*/true);

  // Assert
  const SegmentList expected_top_segments = {
      "intent_1_parent",          "intent_2_parent",
      "latent_interest_1_parent", "latent_interest_2_parent",
      "interest_1_parent",        "interest_2_parent"};
  EXPECT_EQ(expected_top_segments, top_segments);
}

}  // namespace crux_ads

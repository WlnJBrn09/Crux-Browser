/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/segments/top_segments.h"

#include <cstddef>

#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/segments/segment_types.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {
constexpr size_t kSegmentsMaxCount = 2;
}  // namespace

class CruxAdsTopSegmentsTest : public test::TestBase {};

TEST_F(CruxAdsTopSegmentsTest, GetTopChildSegments) {
  // Arrange
  const SegmentList segments = {"parent_1-child", "parent_2-child",
                                "parent_3-child"};

  // Act
  const SegmentList top_segments = GetTopSegments(segments, kSegmentsMaxCount,
                                                  /*parent_only=*/false);

  // Assert
  const SegmentList expected_top_segments = {"parent_1-child",
                                             "parent_2-child"};
  EXPECT_EQ(expected_top_segments, top_segments);
}

TEST_F(CruxAdsTopSegmentsTest, GetEmptyTopChildSegments) {
  EXPECT_THAT(GetTopSegments(/*segments=*/{}, kSegmentsMaxCount,
                             /*parent_only=*/false),
              ::testing::IsEmpty());
}

TEST_F(CruxAdsTopSegmentsTest, GetTopParentSegments) {
  // Arrange
  const SegmentList segments = {"parent_1-child", "parent_2-child",
                                "parent_3-child"};

  // Act
  const SegmentList top_segments = GetTopSegments(segments, kSegmentsMaxCount,
                                                  /*parent_only=*/true);

  // Assert
  const SegmentList expected_top_segments = {"parent_1", "parent_2"};
  EXPECT_EQ(expected_top_segments, top_segments);
}

TEST_F(CruxAdsTopSegmentsTest, GetEmptyTopParentSegments) {
  EXPECT_THAT(GetTopSegments(/*segments=*/{}, kSegmentsMaxCount,
                             /*parent_only=*/false),
              ::testing::IsEmpty());
}

}  // namespace crux_ads

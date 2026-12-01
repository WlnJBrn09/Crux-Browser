/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/segments/segment_util.h"

#include <optional>
#include <utility>

#include "base/test/mock_callback.h"
#include "crux/components/crux_ads/core/internal/account/tokens/test/token_generator_test_util.h"
#include "crux/components/crux_ads/core/internal/ads_core/ads_core_util.h"
#include "crux/components/crux_ads/core/internal/catalog/catalog_info.h"
#include "crux/components/crux_ads/core/internal/catalog/catalog_url_request_json_reader.h"
#include "crux/components/crux_ads/core/internal/catalog/test/catalog_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/file_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/user_engagement/reactions/test/reactions_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "crux/components/crux_ads/core/public/ads_callback.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {

void DislikeSegment(const std::string& segment) {
  mojom::ReactionInfoPtr mojom_reaction =
      test::BuildReaction(mojom::AdType::kNotificationAd);
  mojom_reaction->segment = segment;

  test::MockTokenGenerator(/*count=*/1);
  base::MockCallback<ResultCallback> callback;
  EXPECT_CALL(callback, Run(/*success=*/true));
  GetReactions().ToggleDislikeSegment(std::move(mojom_reaction),
                                      callback.Get());
}

}  // namespace

class CruxAdsSegmentUtilTest : public test::TestBase {};

TEST_F(CruxAdsSegmentUtilTest, GetSegmentsFromCatalog) {
  // Arrange
  std::optional<std::string> contents =
      test::MaybeReadFileToStringAndReplaceTags(
          test::kCatalogWithMultipleCampaignsJsonFilename);
  ASSERT_TRUE(contents);

  std::optional<CatalogInfo> catalog = json::reader::ReadCatalog(*contents);
  ASSERT_TRUE(catalog);

  // Act
  const SegmentList segments = GetSegments(*catalog);

  // Assert
  const SegmentList expected_segments = {"technology & computing",
                                         "untargeted"};
  EXPECT_EQ(expected_segments, segments);
}

TEST_F(CruxAdsSegmentUtilTest, GetSegmentsFromEmptyCatalog) {
  // Act & Assert
  EXPECT_THAT(GetSegments(/*catalog=*/{}), ::testing::IsEmpty());
}

TEST_F(CruxAdsSegmentUtilTest, GetParentSegmentFromParentChildSegment) {
  // Act & Assert
  EXPECT_EQ("technology & computing",
            GetParentSegment("technology & computing-software"));
}

TEST_F(CruxAdsSegmentUtilTest, GetParentSegmentFromParentSegment) {
  // Act & Assert
  EXPECT_EQ("technology & computing",
            GetParentSegment("technology & computing"));
}

TEST_F(CruxAdsSegmentUtilTest, GetParentSegments) {
  // Arrange
  const SegmentList segments = {"technology & computing-software",
                                "personal finance-personal finance",
                                "automotive"};

  // Act
  const SegmentList parent_segments = GetParentSegments(segments);

  // Assert
  const SegmentList expected_parent_segments = {
      "technology & computing", "personal finance", "automotive"};
  EXPECT_EQ(expected_parent_segments, parent_segments);
}

TEST_F(CruxAdsSegmentUtilTest, GetParentSegmentsForEmptyList) {
  // Act & Assert
  EXPECT_THAT(GetParentSegments(/*segments=*/{}), ::testing::IsEmpty());
}

TEST_F(CruxAdsSegmentUtilTest, ShouldFilterMatchingParentChildSegment) {
  // Arrange
  DislikeSegment("parent-child");

  // Act & Assert
  EXPECT_TRUE(ShouldFilterSegment("parent-child"));
}

TEST_F(CruxAdsSegmentUtilTest, ShouldNotFilterNonMatchingParentChildSegment) {
  // Arrange
  DislikeSegment("parent-child");

  // Act & Assert
  EXPECT_FALSE(ShouldFilterSegment("foo-bar"));
}

TEST_F(CruxAdsSegmentUtilTest, ShouldFilterMatchingParentSegment) {
  // Arrange
  DislikeSegment("parent");

  // Act & Assert
  EXPECT_TRUE(ShouldFilterSegment("parent"));
}

TEST_F(CruxAdsSegmentUtilTest, ShouldNotFilterNonMatchingParentSegment) {
  // Arrange
  DislikeSegment("parent");

  // Act & Assert
  EXPECT_FALSE(ShouldFilterSegment("foo"));
}

TEST_F(CruxAdsSegmentUtilTest,
       ShouldFilterAgainstParentForMatchingParentSegmentWithChild) {
  // Arrange
  DislikeSegment("parent");

  // Act & Assert
  EXPECT_TRUE(ShouldFilterSegment("parent-child"));
}

TEST_F(CruxAdsSegmentUtilTest,
       ShouldNotFilterAgainstParentForNonMatchingParentSegmentWithChild) {
  // Arrange
  DislikeSegment("parent");

  // Act & Assert
  EXPECT_FALSE(ShouldFilterSegment("foo-bar"));
}

TEST_F(CruxAdsSegmentUtilTest, HasChildSegment) {
  // Act & Assert
  EXPECT_TRUE(HasChildSegment("technology & computing-windows"));
}

TEST_F(CruxAdsSegmentUtilTest, DoesNotHaveChildSegment) {
  // Act & Assert
  EXPECT_FALSE(HasChildSegment("technology & computing"));
}

}  // namespace crux_ads

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/targeting/behavioral/purchase_intent/model/purchase_intent_model.h"

#include <memory>

#include "base/test/run_until.h"
#include "crux/components/crux_ads/core/internal/common/resources/resource_load_state_types.h"
#include "crux/components/crux_ads/core/internal/common/resources/test/country_components_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/targeting/behavioral/purchase_intent/purchase_intent_processor.h"
#include "crux/components/crux_ads/core/internal/targeting/behavioral/purchase_intent/resource/purchase_intent_resource.h"
#include "url/gurl.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsPurchaseIntentModelTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    resource_ = std::make_unique<PurchaseIntentResource>();
  }

  std::unique_ptr<PurchaseIntentResource> resource_;
};

TEST_F(CruxAdsPurchaseIntentModelTest,
       DoNotGetSegmentsForUnitializedResource) {
  // Arrange
  PurchaseIntentProcessor processor(*resource_);
  processor.Process(GURL("https://www.brave.com/test?foo=bar"));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  EXPECT_THAT(purchase_intent_segments, ::testing::IsEmpty());
}

TEST_F(CruxAdsPurchaseIntentModelTest, DoNotGetSegmentsForExpiredSignals) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  PurchaseIntentProcessor processor(*resource_);
  processor.Process(GURL("https://www.brave.com/test?foo=bar"));

  AdvanceClockBy(base::Days(1));

  processor.Process(GURL("https://www.basicattentiontoken.org/test?bar=foo"));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  EXPECT_THAT(purchase_intent_segments, ::testing::IsEmpty());
}

TEST_F(CruxAdsPurchaseIntentModelTest, DoNotGetSegmentsIfNeverProcessed) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  EXPECT_THAT(purchase_intent_segments, ::testing::IsEmpty());
}

TEST_F(CruxAdsPurchaseIntentModelTest,
       DoNotGetSegmentsIfNeverMatchedFunnelSites) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  PurchaseIntentProcessor processor(*resource_);
  processor.Process(GURL("https://duckduckgo.com/?q=segment+keyword+1"));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  EXPECT_THAT(purchase_intent_segments, ::testing::IsEmpty());
}

TEST_F(CruxAdsPurchaseIntentModelTest, GetSegmentsForPreviouslyMatchedSite) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  PurchaseIntentProcessor processor(*resource_);
  processor.Process(GURL("https://www.brave.com/test?foo=bar"));
  processor.Process(GURL("https://basicattentiontoken.org/test?bar=foo"));
  processor.Process(GURL("https://www.brave.com/test?foo=bar"));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  const SegmentList expected_purchase_intent_segments = {"segment 3",
                                                         "segment 2"};
  EXPECT_EQ(expected_purchase_intent_segments, purchase_intent_segments);
}

TEST_F(CruxAdsPurchaseIntentModelTest,
       GetSegmentsForPreviouslyMatchedSegmentKeyphrases) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  const GURL url = GURL("https://duckduckgo.com/?q=segment+keyword+1&foo=bar");

  PurchaseIntentProcessor processor(*resource_);
  processor.Process(url);
  processor.Process(url);
  processor.Process(url);

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  const SegmentList expected_purchase_intent_segments = {"segment 1"};
  EXPECT_EQ(expected_purchase_intent_segments, purchase_intent_segments);
}

TEST_F(CruxAdsPurchaseIntentModelTest,
       GetSegmentsForPreviouslyMatchedFunnelKeywords) {
  // Arrange
  ads_client_notifier_.NotifyResourceComponentDidChange(
      test::kCountryComponentManifestVersion, test::kCountryComponentId);
  ASSERT_TRUE(base::test::RunUntil([this] { return resource_->GetLoadState() == ResourceLoadStateType::kLoaded; }));

  PurchaseIntentProcessor processor(*resource_);
  processor.Process(
      GURL("https://duckduckgo.com/?q=segment+keyword+1+funnel+keyword+2"));

  // Act
  const SegmentList purchase_intent_segments = GetPurchaseIntentSegments();

  // Assert
  const SegmentList expected_purchase_intent_segments = {"segment 1"};
  EXPECT_EQ(expected_purchase_intent_segments, purchase_intent_segments);
}

}  // namespace crux_ads

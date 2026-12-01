/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/latent_interest/latent_interest_segments.h"

#include <memory>

#include "base/test/mock_callback.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/serving/targeting/user_model/latent_interest/latent_interest_user_model_info.h"
#include "crux/components/crux_ads/core/internal/targeting/test/targeting_test_helper.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsLatentInterestSegmentsTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    targeting_helper_ = std::make_unique<test::TargetingHelper>();
  }

  std::unique_ptr<test::TargetingHelper> targeting_helper_;
};

TEST_F(CruxAdsLatentInterestSegmentsTest, BuildLatentInterestSegments) {
  // Arrange
  targeting_helper_->SimulateLatentInterest();

  // Act & Assert
  base::MockCallback<BuildSegmentsCallback> callback;
  EXPECT_CALL(callback,
              Run(test::TargetingHelper::LatentInterestExpectation().segments));
  BuildLatentInterestSegments(callback.Get());
}

TEST_F(CruxAdsLatentInterestSegmentsTest,
       BuildLatentInterestSegmentsIfNoTargeting) {
  // Act & Assert
  base::MockCallback<BuildSegmentsCallback> callback;
  EXPECT_CALL(callback, Run(/*segments=*/::testing::IsEmpty()));
  BuildLatentInterestSegments(callback.Get());
}

TEST_F(CruxAdsLatentInterestSegmentsTest,
       DoNotBuildLatentInterestSegmentsIfFeatureIsDisabled) {
  // Arrange
  targeting_helper_->SimulateLatentInterest();

  // Act & Assert
  base::MockCallback<BuildSegmentsCallback> callback;
  EXPECT_CALL(callback, Run(/*segments=*/::testing::IsEmpty()));
  BuildLatentInterestSegments(callback.Get());
}

}  // namespace crux_ads

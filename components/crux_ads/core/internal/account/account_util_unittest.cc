/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// pnpm test crux_unit_tests --filter=CruxAds*

#include "crux/components/crux_ads/core/internal/account/account_util.h"

#include <cstddef>

#include "crux/components/crux_ads/core/internal/ad_units/test/ad_test_constants.h"
#include "crux/components/crux_ads/core/internal/ads_core/ads_core_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/settings/test/settings_test_util.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

class CruxAdsAccountUtilTest : public test::TestBase {};

TEST_F(CruxAdsAccountUtilTest, AlwaysAllowDepositsForRewardsUser) {
  // Act & Assert
  for (size_t i = 0; i < static_cast<size_t>(mojom::AdType::kMaxValue); ++i) {
    for (size_t j = 0;
         j < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++j) {
      EXPECT_TRUE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                     static_cast<mojom::AdType>(i),
                                     static_cast<mojom::ConfirmationType>(j)));
    }
  }
}

TEST_F(CruxAdsAccountUtilTest, AllowNewTabPageAdDepositsForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    EXPECT_TRUE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                   mojom::AdType::kNewTabPageAd,
                                   static_cast<mojom::ConfirmationType>(i)));
  }
}

TEST_F(
    CruxAdsAccountUtilTest,
    DoNotAllowNewTabPageAdDepositsForNonRewardsUserIfNewTabPageBackgroundImagesAreDisabled) {
  // Arrange
  test::DisableCruxRewards();

  test::DisableNewTabPageBackgroundImages();

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    EXPECT_FALSE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                    mojom::AdType::kNewTabPageAd,
                                    static_cast<mojom::ConfirmationType>(i)));
  }
}

TEST_F(
    CruxAdsAccountUtilTest,
    DoNotAllowNewTabPageAdDepositsForNonRewardsUserIfSponsoredAdsAreDisabled) {
  // Arrange
  test::DisableCruxRewards();

  test::DisableSponsoredAds();

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    EXPECT_FALSE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                    mojom::AdType::kNewTabPageAd,
                                    static_cast<mojom::ConfirmationType>(i)));
  }
}

TEST_F(
    CruxAdsAccountUtilTest,
    DoNotAllowNewTabPageAdDepositsForNonRewardsUserWhenMetricTypeIsDisabled) {
  // Arrange
  test::DisableCruxRewards();

  UpdateReportMetricState(test::kCreativeInstanceId,
                          mojom::NewTabPageAdMetricType::kDisabled);

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    EXPECT_FALSE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                    mojom::AdType::kNewTabPageAd,
                                    static_cast<mojom::ConfirmationType>(i)));
  }
}

TEST_F(CruxAdsAccountUtilTest,
       DoNotAllowNotificationAdDepositsForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    EXPECT_FALSE(IsAllowedToDeposit(test::kCreativeInstanceId,
                                    mojom::AdType::kNotificationAd,
                                    static_cast<mojom::ConfirmationType>(i)));
  }
}

TEST_F(CruxAdsAccountUtilTest,
       OnlyAllowSearchResultAdConversionDepositForNonRewardsUser) {
  // Arrange
  test::DisableCruxRewards();

  // Act & Assert
  for (size_t i = 0;
       i < static_cast<size_t>(mojom::ConfirmationType::kMaxValue); ++i) {
    const auto confirmation_type = static_cast<mojom::ConfirmationType>(i);

    const bool is_allowed_to_deposit =
        IsAllowedToDeposit(test::kCreativeInstanceId,
                           mojom::AdType::kSearchResultAd, confirmation_type);

    if (confirmation_type == mojom::ConfirmationType::kConversion) {
      EXPECT_TRUE(is_allowed_to_deposit);
    } else {
      EXPECT_FALSE(is_allowed_to_deposit);
    }
  }
}

}  // namespace crux_ads

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_token_info.h"

#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/test/confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConfirmationTokenInfoTest : public test::TestBase {};

TEST_F(CruxAdsConfirmationTokenInfoTest, IsValid) {
  // Act & Assert
  EXPECT_TRUE(test::BuildConfirmationToken().IsValid());
}

TEST_F(CruxAdsConfirmationTokenInfoTest, IsNotValid) {
  // Arrange
  const ConfirmationTokenInfo confirmation_token;

  // Act & Assert
  EXPECT_FALSE(confirmation_token.IsValid());
}

}  // namespace crux_ads

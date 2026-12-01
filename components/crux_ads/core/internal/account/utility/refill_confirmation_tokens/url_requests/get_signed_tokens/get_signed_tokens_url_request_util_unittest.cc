/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/utility/refill_confirmation_tokens/url_requests/get_signed_tokens/get_signed_tokens_url_request_util.h"

#include "base/test/values_test_util.h"
#include "base/values.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_tokens.h"
#include "crux/components/crux_ads/core/internal/account/tokens/confirmation_tokens/confirmation_tokens_util.h"
#include "crux/components/crux_ads/core/internal/account/wallet/test/wallet_test_util.h"
#include "crux/components/crux_ads/core/internal/account/wallet/wallet_info.h"  // IWYU pragma: keep
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/public_key_test_util.h"
#include "crux/components/crux_ads/core/internal/common/challenge_bypass_ristretto/test/unblinded_token_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsGetSignedTokensUrlRequestUtilTest : public test::TestBase {};

TEST_F(CruxAdsGetSignedTokensUrlRequestUtilTest, ParseCaptchaId) {
  // Arrange
  const base::DictValue dict = base::test::ParseJsonDict(
      R"JSON(
          {
            "captcha_id": "daf85dc8-164e-4eb9-a4d4-1836055004b3"
          })JSON");

  // Act & Assert
  EXPECT_EQ("daf85dc8-164e-4eb9-a4d4-1836055004b3", ParseCaptchaId(dict));
}

TEST_F(CruxAdsGetSignedTokensUrlRequestUtilTest, DoNotParseMissingCaptchaId) {
  // Act & Assert
  EXPECT_FALSE(ParseCaptchaId({}));
}

TEST_F(CruxAdsGetSignedTokensUrlRequestUtilTest,
       BuildAndAddConfirmationTokens) {
  // Act
  BuildAndAddConfirmationTokens(cbr::test::GetUnblindedTokens(),
                                cbr::test::GetPublicKey(), test::Wallet());

  // Assert
  EXPECT_FALSE(GetConfirmationTokens().IsEmpty());
}

}  // namespace crux_ads

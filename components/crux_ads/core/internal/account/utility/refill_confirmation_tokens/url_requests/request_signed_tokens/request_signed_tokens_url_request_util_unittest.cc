/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/utility/refill_confirmation_tokens/url_requests/request_signed_tokens/request_signed_tokens_url_request_util.h"

#include "base/test/values_test_util.h"
#include "crux/components/crux_ads/core/internal/account/utility/refill_confirmation_tokens/test/refill_confirmation_tokens_test_util.h"
#include "crux/components/crux_ads/core/internal/account/utility/refill_confirmation_tokens/url_requests/get_signed_tokens/test/get_signed_tokens_url_request_builder_test_constants.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsRequestSignedTokensUrlRequestUtilTest : public test::TestBase {};

TEST_F(CruxAdsRequestSignedTokensUrlRequestUtilTest, ParseNonce) {
  // Act & Assert
  EXPECT_EQ(test::kRequestSignedTokensNonce,
            ParseNonce(base::test::ParseJsonDict(
                test::BuildRequestSignedTokensUrlResponseBody())));
}

TEST_F(CruxAdsRequestSignedTokensUrlRequestUtilTest, DoNotParseMissingNonce) {
  // Act & Assert
  EXPECT_FALSE(ParseNonce({}));
}

}  // namespace crux_ads

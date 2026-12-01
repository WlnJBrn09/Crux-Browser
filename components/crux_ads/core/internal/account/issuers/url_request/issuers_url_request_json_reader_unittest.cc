/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/issuers/url_request/issuers_url_request_json_reader.h"

#include "crux/components/crux_ads/core/internal/account/issuers/issuers_info.h"
#include "crux/components/crux_ads/core/internal/account/issuers/test/issuers_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/test_constants.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsIssuersUrlRequestJsonReaderTest : public test::TestBase {};

TEST(CruxAdsSubdivisionUrlRequestJsonReaderUtilTest, ReadIssuers) {
  // Act & Assert
  const IssuersInfo expected_issuers = test::BuildIssuers();

  EXPECT_EQ(expected_issuers, json::reader::ReadIssuers(R"JSON(
    {
      "ping": 7200000,
      "issuers": [
        {
          "name": "confirmations",
          "publicKeys": [
            {
              "publicKey": "OqhZpUC8B15u+Gc11rQYRl8O3zOSAUIEC2JuDHI32TM="
            },
            {
              "publicKey": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g="
            }
          ]
        },
        {
          "name": "payments",
          "publicKeys": [
            {
              "publicKey": "JiwFR2EU/Adf1lgox+xqOVPuc6a/rxdy/LguFG5eaXg=",
              "associatedValue": "0.0"
            },
            {
              "publicKey": "OqhZpUC8B15u+Gc11rQYRl8O3zOSAUIEC2JuDHI32TM=",
              "associatedValue": "0.1"
            }
          ]
        }
      ]
    })JSON"));
}

TEST(CruxAdsSubdivisionUrlRequestJsonReaderUtilTest,
     DoNotReadIssuersIfMalformedJson) {
  // Act & Assert
  EXPECT_FALSE(json::reader::ReadIssuers(test::kMalformedJson));
}

TEST(CruxAdsSubdivisionUrlRequestJsonReaderUtilTest,
     DoNotReadIssuersIfMissingPing) {
  // Act & Assert
  EXPECT_FALSE(json::reader::ReadIssuers(R"JSON(
    {
      "issuers": [
        {
          "name": "confirmations",
          "publicKeys": [
            {
              "publicKey": "OqhZpUC8B15u+Gc11rQYRl8O3zOSAUIEC2JuDHI32TM="
            },
            {
              "publicKey": "QnShwT9vRebch3WDu28nqlTaNCU5MaOF1n4VV4Q3K1g="
            }
          ]
        },
        {
          "name": "payments",
          "publicKeys": [
            {
              "publicKey": "JiwFR2EU/Adf1lgox+xqOVPuc6a/rxdy/LguFG5eaXg=",
              "associatedValue": "0.0"
            },
            {
              "publicKey": "OqhZpUC8B15u+Gc11rQYRl8O3zOSAUIEC2JuDHI32TM=",
              "associatedValue": "0.1"
            }
          ]
        }
      ]
    })JSON"));
}

TEST(CruxAdsSubdivisionUrlRequestJsonReaderUtilTest,
     DoNotReadIssuersIfMissingTokenIssuers) {
  // Act & Assert
  EXPECT_FALSE(json::reader::ReadIssuers(R"JSON(
    {
      "ping": 7200000
    })JSON"));
}

}  // namespace crux_ads

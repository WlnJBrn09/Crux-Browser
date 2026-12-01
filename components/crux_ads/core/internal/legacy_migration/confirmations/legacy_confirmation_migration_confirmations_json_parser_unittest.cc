/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/legacy_migration/confirmations/legacy_confirmation_migration_confirmations_json_parser.h"

#include "base/test/task_environment.h"
#include "crux/components/crux_ads/core/internal/account/confirmations/confirmation_info.h"
#include "crux/components/crux_ads/core/internal/common/test/test_constants.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads::json::reader {

class CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest
    : public ::testing::Test {
 protected:
  base::test::TaskEnvironment task_environment_;
};

namespace {

// Minimal non-reward confirmation JSON fragment for use in tests.
constexpr char kConfirmationJson[] = R"JSON({
  "confirmations": {
    "queue": [
      {
        "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
        "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
        "type": "view",
        "ad_type": "ad_notification",
        "created_at": 23317004800000000.0,
        "user_data": {}
      }
    ]
  }
})JSON";

}  // namespace

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmations) {
  // Act
  std::optional<ConfirmationList> confirmations =
      ParseConfirmations(kConfirmationJson);

  // Assert
  EXPECT_THAT(confirmations,
              ::testing::Optional(::testing::ElementsAre(::testing::FieldsAre(
                  /*transaction_id*/ "8b742869-6e4a-490c-ac31-31b49130098a",
                  /*creative_instance_id*/
                  "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
                  mojom::ConfirmationType::kViewedImpression,
                  mojom::AdType::kNotificationAd,
                  /*created_at=*/::testing::_,
                  /*reward*/ std::nullopt,
                  /*user_data=*/::testing::_))));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsLegacyInlineContentAdType) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "ad_type": "inline_content_ad",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsLegacyPromotedContentAdType) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "ad_type": "promoted_content_ad",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingTransactionId) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "ad_type": "ad_notification",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingCreativeInstanceId) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "type": "view",
          "ad_type": "ad_notification",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingType) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "ad_type": "ad_notification",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingAdType) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "created_at": 23317004800000000.0,
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingCreatedAt) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "ad_type": "ad_notification",
          "user_data": {}
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseConfirmationsSkipsMissingUserData) {
  // Act
  std::optional<ConfirmationList> confirmations = ParseConfirmations(R"JSON({
    "confirmations": {
      "queue": [
        {
          "transaction_id": "8b742869-6e4a-490c-ac31-31b49130098a",
          "creative_instance_id": "546fe7b0-5047-4f28-a11c-81f14edcf0f6",
          "type": "view",
          "ad_type": "ad_notification",
          "created_at": 23317004800000000.0
        }
      ]
    }
  })JSON");

  // Assert
  EXPECT_THAT(confirmations, ::testing::Optional(::testing::IsEmpty()));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       DoNotParseConfirmationsIfMissingConfirmationsKey) {
  // Act & Assert
  EXPECT_FALSE(ParseConfirmations(R"JSON({"other_key": {}})JSON"));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       DoNotParseConfirmationsIfMissingQueueKey) {
  // Act & Assert
  EXPECT_FALSE(ParseConfirmations(R"JSON({"confirmations": {}})JSON"));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       DoNotParseConfirmationsIfMalformedJson) {
  // Act & Assert
  EXPECT_FALSE(ParseConfirmations(test::kMalformedJson));
}

TEST_F(CruxAdsLegacyConfirmationMigrationConfirmationsJsonParserTest,
       ParseEmptyConfirmationQueue) {
  // Act & Assert
  EXPECT_THAT(ParseConfirmations(R"JSON({"confirmations": {"queue": []}})JSON"),
              ::testing::Optional(::testing::IsEmpty()));
}

}  // namespace crux_ads::json::reader

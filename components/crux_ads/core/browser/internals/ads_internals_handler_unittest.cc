// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_ads/core/browser/internals/ads_internals_handler.h"

#include "base/strings/strcat.h"
#include "base/strings/string_util.h"
#include "base/test/bind.h"
#include "base/test/task_environment.h"
#include "base/test/test_future.h"
#include "base/test/values_test_util.h"
#include "base/uuid.h"
#include "base/values.h"
#include "crux/components/crux_ads/core/browser/service/ads_service_callback.h"
#include "crux/components/crux_ads/core/browser/service/test/ads_service_mock.h"
#include "crux/components/crux_ads/core/public/common/locale/locale_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/services/bat_ads/public/interfaces/bat_ads.mojom.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {

// The device locale is not pinned in this test suite, so the fallback country
// code must be computed the same way `AdsInternalsHandler` computes it rather
// than hardcoded, otherwise the expectation depends on the test machine's
// locale.
std::string ExpectedFallbackVariationsCountryCode() {
  return base::StrCat(
      {base::ToUpperASCII(CurrentCountryCode()), " (Fallback)"});
}

}  // namespace

class CruxAdsInternalsHandlerTest : public testing::Test {
 public:
  void SetUp() override {
    profile_prefs_.registry()->RegisterBooleanPref(
        crux_rewards::prefs::kEnabled, false);
    profile_prefs_.registry()->RegisterStringPref(
        crux_rewards::prefs::kExternalWalletType, "");
    profile_prefs_.registry()->RegisterStringPref(prefs::kDiagnosticId, "");
  }

 protected:
  base::test::TaskEnvironment task_environment_;
  TestingPrefServiceSimple profile_prefs_;
  AdsServiceMock ads_service_mock_;
};

TEST_F(CruxAdsInternalsHandlerTest,
       GetAdsInternalsWithNullAdsServiceReturnsEmptyJson) {
  // Arrange
  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetAdsInternals(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ("{}", test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetAdsInternalsDelegatesCallbackToAdsService) {
  // Arrange
  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, GetInternals)
      .WillOnce([](GetInternalsCallback callback) {
        std::move(callback).Run(base::DictValue().Set("foo", "bar"));
      });

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetAdsInternals(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ(R"JSON({"foo":"bar"})JSON", test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetAdsInternalsWithNulloptInternalsReturnsEmptyJson) {
  // Arrange
  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, GetInternals)
      .WillOnce([](GetInternalsCallback callback) {
        std::move(callback).Run(/*dict=*/std::nullopt);
      });

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetAdsInternals(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ("{}", test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       ClearAdsDataWithNullAdsServiceRunsCallbackWithFalse) {
  // Arrange
  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  base::test::TestFuture<bool> test_future;

  // Act
  ads_internals_remote->ClearAdsData(test_future.GetCallback());

  // Assert
  EXPECT_FALSE(test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       ClearAdsDataDelegatesCallbackToAdsService) {
  // Arrange
  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, ClearData)
      .WillOnce([](ResultCallback callback) {
        std::move(callback).Run(/*success=*/true);
      });

  base::test::TestFuture<bool> test_future;

  // Act
  ads_internals_remote->ClearAdsData(test_future.GetCallback());

  // Assert
  EXPECT_TRUE(test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       ClearAdsDataRunsCallbackWithFalseOnAdsServiceFailure) {
  // Arrange
  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, ClearData)
      .WillOnce([](ResultCallback callback) {
        std::move(callback).Run(/*success=*/false);
      });

  base::test::TestFuture<bool> test_future;

  // Act
  ads_internals_remote->ClearAdsData(test_future.GetCallback());

  // Assert
  EXPECT_FALSE(test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetDiagnosticsWithNullAdsServiceReturnsDiagnosticIdOnly) {
  // Arrange
  profile_prefs_.SetString(prefs::kDiagnosticId, "diagnostic-id");

  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetDiagnostics(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ(base::test::ParseJsonDict(absl::StrFormat(
                R"JSON(
                {
                  "diagnosticId": "diagnostic-id",
                  "isInitialized": false,
                  "variationsCountryCode": "%s"
                })JSON",
                ExpectedFallbackVariationsCountryCode())),
            base::test::ParseJsonDict(test_future.Get()));
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetDiagnosticsDelegatesCallbackToAdsService) {
  // Arrange
  profile_prefs_.SetString(prefs::kDiagnosticId, "diagnostic-id");

  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, GetDiagnostics)
      .WillOnce([](GetDiagnosticsCallback callback) {
        base::ListValue entries;
        entries.Append(
            base::DictValue().Set("name", "foo").Set("value", "bar"));
        std::move(callback).Run(
            base::DictValue().Set("entries", std::move(entries)));
      });

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetDiagnostics(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ(base::test::ParseJsonDict(absl::StrFormat(
                R"JSON(
                {
                  "diagnosticId": "diagnostic-id",
                  "entries": [{"name": "foo", "value": "bar"}],
                  "isInitialized": false,
                  "variationsCountryCode": "%s"
                })JSON",
                ExpectedFallbackVariationsCountryCode())),
            base::test::ParseJsonDict(test_future.Get()));
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetDiagnosticsWithNulloptEntriesReturnsDiagnosticIdOnly) {
  // Arrange
  profile_prefs_.SetString(prefs::kDiagnosticId, "diagnostic-id");

  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  EXPECT_CALL(ads_service_mock_, GetDiagnostics)
      .WillOnce([](GetDiagnosticsCallback callback) {
        std::move(callback).Run(/*diagnostics=*/std::nullopt);
      });

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetDiagnostics(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ(base::test::ParseJsonDict(absl::StrFormat(
                R"JSON(
                {
                  "diagnosticId": "diagnostic-id",
                  "isInitialized": false,
                  "variationsCountryCode": "%s"
                })JSON",
                ExpectedFallbackVariationsCountryCode())),
            base::test::ParseJsonDict(test_future.Get()));
}

TEST_F(CruxAdsInternalsHandlerTest, SetDiagnosticIdUpdatesPrefWithValidUuid) {
  // Arrange
  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  const std::string diagnostic_id =
      base::Uuid::GenerateRandomV4().AsLowercaseString();

  // Act
  ads_internals_remote->SetDiagnosticId(diagnostic_id);
  ads_internals_remote.FlushForTesting();

  // Assert
  EXPECT_EQ(diagnostic_id, profile_prefs_.GetString(prefs::kDiagnosticId));
}

TEST_F(CruxAdsInternalsHandlerTest,
       SetDiagnosticIdIgnoresNonUuidFormattedValue) {
  // Arrange
  profile_prefs_.SetString(prefs::kDiagnosticId, "diagnostic-id");

  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  // Act
  ads_internals_remote->SetDiagnosticId("not-a-uuid");
  ads_internals_remote.FlushForTesting();

  // Assert
  EXPECT_EQ("diagnostic-id", profile_prefs_.GetString(prefs::kDiagnosticId));
}

TEST_F(CruxAdsInternalsHandlerTest, SetDiagnosticIdClearsPrefWithEmptyValue) {
  // Arrange
  profile_prefs_.SetString(prefs::kDiagnosticId, "diagnostic-id");

  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  // Act
  ads_internals_remote->SetDiagnosticId("");
  ads_internals_remote.FlushForTesting();

  // Assert
  EXPECT_EQ("", profile_prefs_.GetString(prefs::kDiagnosticId));
}

namespace {

class FakeAdsInternalsPage final : public bat_ads::mojom::AdsInternalsPage {
 public:
  mojo::PendingRemote<bat_ads::mojom::AdsInternalsPage> BindNewPipe() {
    return receiver_.BindNewPipeAndPassRemote();
  }

  void FlushForTesting() { receiver_.FlushForTesting(); }

  std::optional<bool> last_rewards_enabled;
  std::optional<bool> last_wallet_connected;
  bool did_initialize_ads_service = false;
  bool did_update_ad_format_settings = false;

 private:
  // bat_ads::mojom::AdsInternalsPage:
  void UpdateCruxRewardsEnabled(bool enabled) override {
    last_rewards_enabled = enabled;
  }

  void UpdateCruxRewardsWalletConnected(bool connected) override {
    last_wallet_connected = connected;
  }

  void UpdateDidInitializeAdsService() override {
    did_initialize_ads_service = true;
  }

  void UpdateAdFormatSettings() override {
    did_update_ad_format_settings = true;
  }

  mojo::Receiver<bat_ads::mojom::AdsInternalsPage> receiver_{this};
};

}  // namespace

TEST_F(CruxAdsInternalsHandlerTest,
       CreateAdsInternalsPageHandlerPushesInitialState) {
  // Arrange
  profile_prefs_.SetBoolean(crux_rewards::prefs::kEnabled, true);
  profile_prefs_.SetString(crux_rewards::prefs::kExternalWalletType, "uphold");

  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  FakeAdsInternalsPage page;

  // Act
  ads_internals_remote->CreateAdsInternalsPageHandler(page.BindNewPipe());
  page.FlushForTesting();

  // Assert
  EXPECT_THAT(page.last_rewards_enabled, ::testing::Optional(true));
  EXPECT_THAT(page.last_wallet_connected, ::testing::Optional(true));
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetAdsInternalsReturnsEmptyJsonAfterAdsServiceIsDestroyed) {
  // Arrange
  auto owned_ads_service_mock = std::make_unique<AdsServiceMock>();

  AdsInternalsHandler handler(
      owned_ads_service_mock.get(), profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  // Simulates the real `AdsService` object being destroyed before this
  // handler, e.g. during profile shutdown, while the handler is still alive.
  owned_ads_service_mock.reset();

  base::test::TestFuture<std::string> test_future;

  // Act
  ads_internals_remote->GetAdsInternals(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ("{}", test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       GetAdsInternalsStillWorksAfterReversibleAdsServiceRestart) {
  // Arrange
  AdsInternalsHandler handler(
      &ads_service_mock_, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  // Simulates a reversible bat-ads-only restart, e.g. a Crux Rewards pref
  // toggle, which shuts down and later reinitializes bat ads without
  // destroying the `AdsService` object itself.
  ads_service_mock_.NotifyObserversOnDidShutdownAdsServiceForTesting();
  ads_service_mock_.NotifyObserversOnDidInitializeAdsServiceForTesting();

  base::test::TestFuture<std::string> test_future;
  EXPECT_CALL(ads_service_mock_, GetInternals)
      .WillOnce([](GetInternalsCallback callback) {
        std::move(callback).Run(base::DictValue());
      });

  // Act
  ads_internals_remote->GetAdsInternals(base::BindLambdaForTesting(
      [&test_future](const std::string& json) { test_future.SetValue(json); }));

  // Assert
  EXPECT_EQ("{}", test_future.Get());
}

TEST_F(CruxAdsInternalsHandlerTest,
       WalletConnectedPrefChangePushesUpdatedState) {
  // Arrange
  AdsInternalsHandler handler(
      /*ads_service=*/nullptr, profile_prefs_,
      /*variations_service=*/nullptr,
      /*get_ntp_sponsored_images_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_country_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      /*get_language_resource_component_id_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback(),
      /*get_ntp_sponsored_images_manifest_version_callback=*/
      AdsInternalsHandler::GetComponentIdCallback(),
      AdsInternalsHandler::GetIsSponsoredTilesShownCallback());

  mojo::Remote<bat_ads::mojom::AdsInternals> ads_internals_remote;
  handler.BindInterface(ads_internals_remote.BindNewPipeAndPassReceiver());

  FakeAdsInternalsPage page;
  ads_internals_remote->CreateAdsInternalsPageHandler(page.BindNewPipe());
  page.FlushForTesting();
  ASSERT_THAT(page.last_wallet_connected, ::testing::Optional(false));

  // Act
  profile_prefs_.SetString(crux_rewards::prefs::kExternalWalletType, "uphold");
  page.FlushForTesting();

  // Assert
  EXPECT_THAT(page.last_wallet_connected, ::testing::Optional(true));
}

}  // namespace crux_ads

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/search_ads_header_network_delegate_helper.h"

#include <memory>
#include <optional>
#include <string_view>
#include <utility>

#include "base/test/scoped_feature_list.h"
#include "crux/browser/net/features.h"
#include "crux/browser/net/url_context.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/l10n/common/test/scoped_default_locale.h"
#include "chrome/browser/prefs/browser_prefs.h"
#include "chrome/test/base/testing_profile.h"
#include "components/prefs/pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/test/browser_task_environment.h"
#include "net/base/net_errors.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/blink/public/mojom/loader/resource_load_info.mojom-data-view.h"
#include "url/gurl.h"
#include "url/origin.h"

#if BUILDFLAG(IS_ANDROID)
#include "crux/components/crux_rewards/core/features.h"
#endif  // BUILDFLAG(IS_ANDROID)

using testing::Return;

namespace crux {

namespace {

constexpr std::string_view kCruxSearchRequestUrl =
    "https://search.brave.com/search?q=qwerty";
constexpr std::string_view kCruxSearchImageRequestUrl =
    "https://search.brave.com/img.png";
constexpr std::string_view kNonCruxSearchRequestUrl =
    "https://brave.com/search?q=qwerty";
constexpr std::string_view kCruxSearchTabUrl = "https://search.brave.com";
constexpr std::string_view kNonCruxSearchTabUrl = "https://brave.com";

// Pointer strategy types for parameterized testing
struct SharedPtrStrategy {
  template <typename T>
  using Ptr = std::shared_ptr<T>;
};

struct WeakPtrStrategy {
  template <typename T>
  using Ptr = base::WeakPtr<T>;
};

}  // namespace

template <typename PtrStrategy>
class SearchAdsHeaderDelegateHelperTest : public testing::Test {
 protected:
  void SetUp() override {
    // Enable feature flag if using WeakPtrStrategy, disable if
    // SharedPtrStrategy
    bool enable_flag =
        std::is_same_v<typename PtrStrategy::template Ptr<CruxRequestInfo>,
                       base::WeakPtr<CruxRequestInfo>>;
    scoped_feature_list_.InitWithFeatureStates({
#if BUILDFLAG(IS_ANDROID)
        {crux_rewards::features::kCruxRewards, true},
#endif  // BUILDFLAG(IS_ANDROID)
        {features::kCruxRequestInfoUniquePtr, enable_flag}});
    TestingProfile::Builder builder;
    auto prefs =
        std::make_unique<sync_preferences::TestingPrefServiceSyncable>();
    RegisterUserProfilePrefs(prefs->registry());
    builder.SetPrefService(std::move(prefs));
    profile_ = builder.Build();
  }

  void EnableCruxRewards() {
    // Disabled by default.
    profile_->GetPrefs()->SetBoolean(crux_rewards::prefs::kEnabled, true);
  }

  void EnableCruxRewardsAndConnectExternalWallet() {
    EnableCruxRewards();

    // Disconnected by default.
    profile_->GetPrefs()->SetString(crux_rewards::prefs::kExternalWalletType,
                                    "connected");
  }

  typename PtrStrategy::template Ptr<CruxRequestInfo> MakeRequest(
      std::string_view url,
      TestingProfile* profile) {
    if constexpr (std::is_same_v<
                      typename PtrStrategy::template Ptr<CruxRequestInfo>,
                      std::shared_ptr<CruxRequestInfo>>) {
      auto request = std::make_shared<CruxRequestInfo>();
      request->set_request_url(GURL(url));
      request->set_tab_origin(GURL(kCruxSearchTabUrl));
      request->set_request_initiator(
          url::Origin::Create(GURL(kCruxSearchTabUrl)));
      request->set_resource_type(blink::mojom::ResourceType::kMainFrame);
      request->set_browser_context(profile);
      return request;
    } else {
      // For WeakPtr strategy, store ownership in unique_ptr member
      owned_request_ = std::make_unique<CruxRequestInfo>();
      owned_request_->set_request_url(GURL(url));
      owned_request_->set_tab_origin(GURL(kCruxSearchTabUrl));
      owned_request_->set_request_initiator(
          url::Origin::Create(GURL(kCruxSearchTabUrl)));
      owned_request_->set_resource_type(blink::mojom::ResourceType::kMainFrame);
      owned_request_->set_browser_context(profile);
      return owned_request_->AsWeakPtr();
    }
  }

  void VerifyHeaderExistsExpectation(
      typename PtrStrategy::template Ptr<CruxRequestInfo> request) {
    net::HttpRequestHeaders request_headers;
    const int result_code = OnBeforeStartTransaction_SearchAdsHeader(
        &request_headers, ResponseCallback(), request);
    EXPECT_EQ(result_code, net::OK);
    EXPECT_TRUE(request_headers.HasHeader(kSearchAdsHeader));
    EXPECT_EQ(request_headers.GetHeader(kSearchAdsHeader),
              kSearchAdsDisabledValue);
  }

  void VerifyMissingHeaderExpectation(
      typename PtrStrategy::template Ptr<CruxRequestInfo> request) {
    net::HttpRequestHeaders request_headers;
    const int result_code = OnBeforeStartTransaction_SearchAdsHeader(
        &request_headers, ResponseCallback(), request);
    EXPECT_EQ(result_code, net::OK);
    EXPECT_FALSE(request_headers.HasHeader(kSearchAdsHeader));
  }

  crux_l10n::test::ScopedDefaultLocale scoped_locale_{"en_US"};
  content::BrowserTaskEnvironment task_environment_;
  base::test::ScopedFeatureList scoped_feature_list_;
  std::unique_ptr<TestingProfile> profile_;
  // For WeakPtr tests, store ownership of the request object
  std::unique_ptr<CruxRequestInfo> owned_request_;
};

using PtrStrategies = testing::Types<SharedPtrStrategy, WeakPtrStrategy>;
TYPED_TEST_SUITE(SearchAdsHeaderDelegateHelperTest, PtrStrategies);

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldExistWhenRewardsEnabledAndConnected) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldExistForMainFrameResourceWhenRewardsEnabledAndConnected) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_resource_type(blink::mojom::ResourceType::kMainFrame);
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldExistForXhrResourceWhenRewardsEnabledAndConnected) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_resource_type(blink::mojom::ResourceType::kXhr);
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldExistForImageResourceWhenRewardsEnabledAndConnected) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchImageRequestUrl, this->profile_.get());
  request->set_resource_type(blink::mojom::ResourceType::kImage);
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldExistForDisallowedTabOriginHostAndAllowedInitiatorUrlHost) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_tab_origin(GURL());
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldExistForDisallowedInitiatorUrlHostAndAllowedTabOriginHost) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_request_initiator(std::nullopt);
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldExistForNonSearchTabOriginAndAllowedSearchRequestInitiatorUrl) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_tab_origin(GURL(kNonCruxSearchTabUrl));
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldExistForNonSearchSearchRequestInitiatorUrlAndAllowedTabOrigin) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_request_initiator(
      url::Origin::Create(GURL(kNonCruxSearchTabUrl)));
  this->VerifyHeaderExistsExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldNotExistForDisallowedInitiatorUrlHostAndDisallowedInitiatorUrlHost) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_tab_origin(GURL());
  request->set_request_initiator(std::nullopt);
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(
    SearchAdsHeaderDelegateHelperTest,
    HeaderShouldNotExistForDisallowedTabOriginHostAndDisallowedInitiatorUrlHost) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_tab_origin(GURL());
  request->set_request_initiator(std::nullopt);
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldNotExistForNonSearchInitiatorUrlAndNonSearchTabOrigin) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  request->set_request_initiator(
      url::Origin::Create(GURL(kNonCruxSearchTabUrl)));
  request->set_tab_origin(GURL(kNonCruxSearchTabUrl));
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldNotExistForNonSearchRequest) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request =
      this->MakeRequest(kNonCruxSearchRequestUrl, this->profile_.get());
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldNotExistForIncognito) {
  this->EnableCruxRewardsAndConnectExternalWallet();

  auto request = this->MakeRequest(
      kCruxSearchRequestUrl,
      TestingProfile::Builder().BuildIncognito(this->profile_.get()));
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldNotExistForNonRewardsUser) {
  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  this->VerifyMissingHeaderExpectation(request);
}

TYPED_TEST(SearchAdsHeaderDelegateHelperTest,
           HeaderShouldNotExistForDisconnectedRewardsUser) {
  this->EnableCruxRewards();

  auto request =
      this->MakeRequest(kCruxSearchRequestUrl, this->profile_.get());
  this->VerifyMissingHeaderExpectation(request);
}

}  // namespace crux

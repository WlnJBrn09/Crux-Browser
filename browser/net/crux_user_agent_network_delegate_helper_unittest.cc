/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_user_agent_network_delegate_helper.h"

#include <optional>
#include <string>

#include "base/test/scoped_feature_list.h"
#include "crux/browser/net/features.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "net/base/net_errors.h"
#include "net/http/http_request_headers.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

constexpr char kSecCHUAHeader[] = "Sec-CH-UA";
constexpr char kSecCHUAFullVersionListHeader[] = "Sec-CH-UA-Full-Version-List";
constexpr char kSecCHUACrux[] =
    "\"Chromium\";v=\"140\", \"Crux\";v=\"140\", \"NotABrand\";v=\"99\"";
constexpr char kSecCHUAGoogleChrome[] =
    "\"Chromium\";v=\"140\", \"Google Chrome\";v=\"140\", "
    "\"NotABrand\";v=\"99\"";
constexpr char kSecCHUACruxFullVersionList[] =
    "\"Chromium\";v=\"140.0.0.0\", \"Not/A)Brand\";v=\"24.0.0.0\", "
    "\"Crux\";v=\"140.0.0.0\"";
constexpr char kSecCHUAGoogleChromeFullVersionList[] =
    "\"Chromium\";v=\"140.0.0.0\", \"Not/A)Brand\";v=\"24.0.0.0\", "
    "\"Google Chrome\";v=\"140.0.0.0\"";
constexpr char kSecCHUAMock[] = "Sec-CH-Mock";

namespace crux {

struct UserAgentTestResult {
  std::optional<std::string> header_value;
  std::optional<std::string> full_version_list_header_value;
};

namespace {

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
class CruxUserAgentNetworkDelegateHelperTest : public ::testing::Test {
 protected:
  void SetUp() override {
    auto* exceptions =
        crux_user_agent::CruxUserAgentExceptions::GetInstance();
    exceptions->AddToExceptedDomainsForTesting("excepted.com");
    exceptions->SetIsReadyForTesting();

    // Enable feature flag if using WeakPtrStrategy, disable if
    // SharedPtrStrategy
    bool enable_flag =
        std::is_same_v<typename PtrStrategy::template Ptr<CruxRequestInfo>,
                       base::WeakPtr<CruxRequestInfo>>;
    scoped_feature_list_.InitWithFeatureState(
        features::kCruxRequestInfoUniquePtr, enable_flag);
  }

  UserAgentTestResult RunUserAgentTest(bool feature_enabled,
                                       const std::string& tab_origin,
                                       const std::string& header_name_1,
                                       const std::string& header_value_1,
                                       const std::string& header_name_2,
                                       const std::string& header_value_2) {
    base::test::ScopedFeatureList feature_list;
    if (feature_enabled) {
      feature_list.InitAndEnableFeature(
          crux_user_agent::features::kUseCruxUserAgent);
    } else {
      feature_list.InitAndDisableFeature(
          crux_user_agent::features::kUseCruxUserAgent);
    }
    net::HttpRequestHeaders headers;
    headers.SetHeader(header_name_1, header_value_1);
    headers.SetHeader(header_name_2, header_value_2);

    typename PtrStrategy::template Ptr<CruxRequestInfo> ctx;
    if constexpr (std::is_same_v<
                      typename PtrStrategy::template Ptr<CruxRequestInfo>,
                      std::shared_ptr<CruxRequestInfo>>) {
      ctx = std::make_shared<CruxRequestInfo>();
    } else {
      owned_request_ = std::make_unique<CruxRequestInfo>();
      ctx = owned_request_->AsWeakPtr();
    }
    ctx->set_tab_origin(GURL(tab_origin));
    int result = OnBeforeStartTransaction_UserAgentWork(&headers, {}, ctx);
    EXPECT_EQ(result, net::OK);
    return {headers.GetHeader(kSecCHUAHeader),
            headers.GetHeader(kSecCHUAFullVersionListHeader)};
  }

  // For WeakPtr tests, store ownership of the request object
  std::unique_ptr<CruxRequestInfo> owned_request_;
  base::test::ScopedFeatureList scoped_feature_list_;
};

using PtrStrategies = testing::Types<SharedPtrStrategy, WeakPtrStrategy>;
TYPED_TEST_SUITE(CruxUserAgentNetworkDelegateHelperTest, PtrStrategies);

TYPED_TEST(CruxUserAgentNetworkDelegateHelperTest,
           ReplacesCruxWithGoogleChromeIfExcepted) {
  auto res = this->RunUserAgentTest(
      /*feature_enabled=*/true, "https://excepted.com", kSecCHUAHeader,
      kSecCHUACrux, kSecCHUAFullVersionListHeader,
      kSecCHUACruxFullVersionList);
  ASSERT_TRUE(res.header_value.has_value());
  ASSERT_TRUE(res.full_version_list_header_value.has_value());
  EXPECT_EQ(res.header_value.value(), kSecCHUAGoogleChrome);
  EXPECT_EQ(res.full_version_list_header_value.value(),
            kSecCHUAGoogleChromeFullVersionList);
}

TYPED_TEST(CruxUserAgentNetworkDelegateHelperTest,
           DoesNotReplaceCruxWithGoogleChromeIfNotExcepted) {
  auto res = this->RunUserAgentTest(
      /*feature_enabled=*/true, "https://not-excepted.com", kSecCHUAHeader,
      kSecCHUACrux, kSecCHUAFullVersionListHeader,
      kSecCHUACruxFullVersionList);
  ASSERT_TRUE(res.header_value.has_value());
  ASSERT_TRUE(res.full_version_list_header_value.has_value());
  EXPECT_EQ(res.header_value.value(), kSecCHUACrux);
  EXPECT_EQ(res.full_version_list_header_value.value(),
            kSecCHUACruxFullVersionList);
}

TYPED_TEST(CruxUserAgentNetworkDelegateHelperTest,
           DoesNotReplaceCruxWithGoogleChromeIfHeaderNotSet) {
  auto res = this->RunUserAgentTest(
      /*feature_enabled=*/true, "https://excepted.com", kSecCHUAMock,
      kSecCHUACrux, kSecCHUAMock, kSecCHUACruxFullVersionList);
  EXPECT_FALSE(res.header_value.has_value());
  EXPECT_FALSE(res.full_version_list_header_value.has_value());
}

TYPED_TEST(CruxUserAgentNetworkDelegateHelperTest,
           DoesNotReplaceCruxWithGoogleChromeIfHeaderSetToEmpty) {
  auto res = this->RunUserAgentTest(
      /*feature_enabled=*/true, "https://excepted.com", kSecCHUAHeader, "",
      kSecCHUAFullVersionListHeader, "");
  ASSERT_TRUE(res.header_value.has_value());
  ASSERT_TRUE(res.full_version_list_header_value.has_value());
  EXPECT_EQ(res.header_value.value(), "");
  EXPECT_EQ(res.full_version_list_header_value.value(), "");
  EXPECT_THAT(*res.header_value, testing::Not(testing::HasSubstr("\"Crux\"")));
  EXPECT_THAT(*res.full_version_list_header_value,
              testing::Not(testing::HasSubstr("\"Crux\"")));
  EXPECT_THAT(*res.header_value,
              testing::Not(testing::HasSubstr("\"Google Chrome\"")));
  EXPECT_THAT(res.full_version_list_header_value.value(),
              testing::Not(testing::HasSubstr("\"Google Chrome\"")));
}

TYPED_TEST(CruxUserAgentNetworkDelegateHelperTest,
           DoesNotReplaceCruxWithGoogleChromeIfFeatureIsDisabled) {
  auto res = this->RunUserAgentTest(
      /*feature_enabled=*/false, "https://excepted.com", kSecCHUAHeader,
      kSecCHUACrux, kSecCHUAFullVersionListHeader,
      kSecCHUACruxFullVersionList);
  ASSERT_TRUE(res.header_value.has_value());
  ASSERT_TRUE(res.full_version_list_header_value.has_value());
  EXPECT_EQ(res.header_value.value(), kSecCHUACrux);
  EXPECT_EQ(res.full_version_list_header_value.value(),
            kSecCHUACruxFullVersionList);
}

}  // namespace crux

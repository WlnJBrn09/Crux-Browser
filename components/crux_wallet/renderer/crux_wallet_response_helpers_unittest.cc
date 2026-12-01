/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/common/crux_wallet_response_helpers.h"

#include <string>

#include "base/strings/string_number_conversions.h"
#include "base/test/values_test_util.h"
#include "base/values.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "testing/gtest/include/gtest/gtest.h"

using base::test::ParseJson;

namespace crux_wallet {

TEST(CruxWalletResponseHelpersTest, GetProviderErrorDictionary) {
  mojom::ProviderError code = mojom::ProviderError::kUnsupportedMethod;
  std::string message = "HTTP Status code: " + base::NumberToString(400);
  base::Value result = GetProviderErrorDictionary(code, message);
  EXPECT_EQ(result, base::Value(base::DictValue()
                                    .Set("code", static_cast<int>(code))
                                    .Set("message", message)));
}

TEST(CruxWalletResponseHelpersTest,
     GetProviderRequestReturnFromEthJsonResponseError) {
  std::string response =
      "{\"jsonrpc\":\"2.0\",\"id\":2025678280,\"error\":{\"code\":-32601,"
      "\"message\":\"The method eth_accountsq does not exist/is not "
      "available\"}}";
  bool reject = false;
  base::Value result = GetProviderRequestReturnFromEthJsonResponse(
      200, ParseJson(response), &reject);
  EXPECT_TRUE(reject);
  EXPECT_EQ(result, ParseJson(R"({
    "code": -32601,
    "message": "The method eth_accountsq does not exist/is not available"
  })"));
}

TEST(CruxWalletResponseHelpersTest,
     GetProviderRequestReturnFromEthJsonResponseErrorHTTP) {
  bool reject = false;
  base::Value result =
      GetProviderRequestReturnFromEthJsonResponse(400, base::Value(), &reject);
  constexpr int kExpectedCode =
      static_cast<int>(mojom::ProviderError::kUnsupportedMethod);
  EXPECT_EQ(result, base::Value(base::DictValue()
                                    .Set("code", kExpectedCode)
                                    .Set("message", "HTTP Status code: 400")));
}

TEST(CruxWalletResponseHelpersTest,
     GetProviderRequestReturnFromEthJsonResponseSuccess) {
  std::string response =
      "{\"jsonrpc\":\"2.0\",\"id\":2025678280,\"result\":\"0xbb4323\"}";
  bool reject = false;
  auto result = GetProviderRequestReturnFromEthJsonResponse(
      200, ParseJson(response), &reject);

  EXPECT_TRUE(result.is_string());
  EXPECT_FALSE(reject);
  EXPECT_EQ(result.GetString(), "0xbb4323");
}

TEST(CruxWalletResponseHelpersTest,
     GetProviderRequestReturnFromEthJsonResponseNoResult) {
  bool reject = false;
  base::Value result = GetProviderRequestReturnFromEthJsonResponse(
      200, ParseJson(R"({"jsonrpc":"2.0","id":1})"), &reject);
  EXPECT_TRUE(reject);
  ASSERT_TRUE(result.is_dict());
  auto& dict = result.GetDict();
  const auto result_code = dict.FindInt("code");
  const auto* result_message = dict.FindString("message");
  ASSERT_TRUE(result_code);
  ASSERT_TRUE(result_message);
  EXPECT_EQ(*result_code,
            static_cast<int>(mojom::ProviderError::kUnsupportedMethod));
  EXPECT_EQ(*result_message, "Invalid response: no result field");
}

TEST(CruxWalletResponseHelpersTest,
     GetProviderRequestReturnFromEthJsonResponseNotDict) {
  bool reject = false;
  base::Value result =
      GetProviderRequestReturnFromEthJsonResponse(200, base::Value(), &reject);
  EXPECT_TRUE(reject);
  ASSERT_TRUE(result.is_dict());
  auto& dict = result.GetDict();
  const auto result_code = dict.FindInt("code");
  const auto* result_message = dict.FindString("message");
  ASSERT_TRUE(result_code);
  ASSERT_TRUE(result_message);
  EXPECT_EQ(*result_code,
            static_cast<int>(mojom::ProviderError::kUnsupportedMethod));
  EXPECT_EQ(*result_message, "Invalid response: JSON is not a dict");
}

TEST(CruxWalletResponseHelpersTest, ToProviderResponseEmpty) {
  auto result = ToProviderResponse(base::Value(), nullptr, nullptr);

  EXPECT_EQ(result, ParseJson(R"({"id": null, "jsonrpc": "2.0"})"));
}

TEST(CruxWalletResponseHelpersTest, ToProviderResponseSuccess) {
  base::Value value("test");
  base::Value result = ToProviderResponse(base::Value(2), &value, nullptr);

  EXPECT_EQ(result,
            ParseJson(R"({"id": 2, "jsonrpc": "2.0", "result": "test"})"));
}

TEST(CruxWalletResponseHelpersTest, ToProviderResponseError) {
  base::Value value("test");
  base::Value error("error");
  base::Value result = ToProviderResponse(base::Value("hi"), &value, &error);

  EXPECT_EQ(result, ParseJson(R"({
    "id": "hi",
    "jsonrpc": "2.0",
    "result": "test",
    "error": "error"
  })"));
}

}  // namespace crux_wallet

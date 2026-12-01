/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_system_request_handler.h"

#include <string>

#include "crux/components/constants/network_constants.h"
#include "services/network/public/cpp/resource_request.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux {

TEST(CruxSystemRequestHandlerTest, AddBraveServiceKeyHeaderForCrux) {
  GURL url("https://demo.brave.com");
  network::ResourceRequest request;

  request.url = url;
  crux::AddCruxServicesKeyHeader(&request);
  auto key = request.headers.GetHeader(kCruxServicesKeyHeader);
  ASSERT_TRUE(key);
  EXPECT_EQ(*key, CruxServicesKeyForTesting());
}

TEST(CruxSystemRequestHandlerTest, AddBraveServiceKeyHeaderForCruxSoftware) {
  GURL url("https://demo.bravesoftware.com");
  network::ResourceRequest request;

  request.url = url;
  crux::AddCruxServicesKeyHeader(&request);
  auto key = request.headers.GetHeader(kCruxServicesKeyHeader);
  ASSERT_TRUE(key);
  EXPECT_EQ(*key, CruxServicesKeyForTesting());
}

TEST(CruxSystemRequestHandlerTest, DontAddBraveServiceKeyHeader) {
  GURL url("https://demo.example.com");
  network::ResourceRequest request;

  request.url = url;
  crux::AddCruxServicesKeyHeader(&request);
  auto key = request.headers.GetHeader(kCruxServicesKeyHeader);
  ASSERT_FALSE(key);
}

}  // namespace crux

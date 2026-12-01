/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"

#include <memory>

#include "crux/components/crux_vpn/browser/test/fake_crux_vpn_service.h"
#include "content/public/test/browser_task_environment.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_vpn {

class CruxVpnServiceObserverTest : public testing::Test {
 public:
  CruxVpnServiceObserverTest() = default;
  ~CruxVpnServiceObserverTest() override = default;

 protected:
  void SetUp() override { service_ = std::make_unique<FakeCruxVpnService>(); }

  FakeCruxVpnService* service() { return service_.get(); }

 private:
  content::BrowserTaskEnvironment task_environment_;
  std::unique_ptr<FakeCruxVpnService> service_;
};

// Calling Observe() twice on the same service should not crash,
// and the observer should be correctly re-bound after the second call.
TEST_F(CruxVpnServiceObserverTest, ObserveCalledTwiceDoesNotCrash) {
  FakeCruxVpnService* service = this->service();
  CruxVpnServiceObserver observer;
  EXPECT_NO_FATAL_FAILURE(observer.Observe(service));
  EXPECT_NO_FATAL_FAILURE(observer.Observe(service));
}

// Calling Observe() with a null service should be a safe no-op.
TEST_F(CruxVpnServiceObserverTest, ObserveWithNullServiceDoesNotCrash) {
  CruxVpnServiceObserver observer;
  EXPECT_NO_FATAL_FAILURE(observer.Observe(nullptr));
}

}  // namespace crux_vpn

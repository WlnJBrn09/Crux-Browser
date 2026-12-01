/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_UTIL_H_
#define CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_UTIL_H_

#include <optional>
#include <string>

#include "base/files/file_path.h"
#include "crux/components/crux_rewards/content/rewards_service_impl.h"
#include "net/test/embedded_test_server/embedded_test_server.h"
#include "url/gurl.h"

class BrowserWindowInterface;

namespace crux_rewards::test_util {

void GetTestDataDir(base::FilePath* test_data_dir);

GURL GetRewardsUrl();

GURL GetRewardsInternalsUrl();

GURL GetNewTabUrl();

void StartProcess(RewardsServiceImpl* rewards_service);

GURL GetUrl(net::EmbeddedTestServer* https_server,
            const std::string& publisher_key,
            const std::string& path = "");

void ActivateTabAtIndex(BrowserWindowInterface* browser, const int index);

std::string BalanceDoubleToString(double amount);

std::string GetUpholdExternalAddress();

void NavigateToPublisherPage(BrowserWindowInterface* browser,
                             net::EmbeddedTestServer* https_server,
                             const std::string& publisher_key,
                             const std::string& path = "");

void NavigateToPublisherAndWaitForUpdate(BrowserWindowInterface* browser,
                                         net::EmbeddedTestServer* https_server,
                                         const std::string& publisher_key);

void WaitForEngineStop(RewardsServiceImpl* rewards_service);

void WaitForAutoContributeVisitTime();

void CreateRewardsWallet(RewardsServiceImpl* rewards_service,
                         const std::string& country = "US");

void SetOnboardingBypassed(BrowserWindowInterface* browser,
                           bool bypassed = true);

}  // namespace crux_rewards::test_util

#endif  // CRUX_BROWSER_CRUX_REWARDS_TEST_UTIL_REWARDS_BROWSERTEST_UTIL_H_

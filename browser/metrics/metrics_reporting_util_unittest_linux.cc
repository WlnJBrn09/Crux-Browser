/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/environment.h"
#include "crux/browser/metrics/metrics_reporting_util.h"
#include "chrome/common/channel_info.h"
#include "components/version_info/channel.h"
#include "testing/gtest/include/gtest/gtest.h"

TEST(MetricsUtilTest, DefaultValueTest) {
#if defined(OFFICIAL_BUILD)
  auto env = base::Environment::Create();

  // Reporting is off by default on every channel.
  for (const char* channel :
       {LINUX_CHANNEL_STABLE, LINUX_CHANNEL_BETA, LINUX_CHANNEL_DEV,
        CRUX_LINUX_CHANNEL_NIGHTLY}) {
    env->SetVar("CHROME_VERSION_EXTRA", channel);
    EXPECT_FALSE(GetDefaultPrefValueForMetricsReporting()) << channel;
  }
#else   // OFFICIAL_BUILD
  EXPECT_EQ(version_info::Channel::UNKNOWN, chrome::GetChannel());
  EXPECT_FALSE(GetDefaultPrefValueForMetricsReporting());
#endif
}

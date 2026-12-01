/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"

#include "base/files/file_util.h"
#include "base/files/scoped_temp_dir.h"
#include "base/task/current_thread.h"
#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_user_agent {

class CruxUserAgentExceptionsUnitTest : public testing::Test {
 public:
  CruxUserAgentExceptionsUnitTest() {}

 protected:
  base::test::TaskEnvironment task_environment_{
      base::test::TaskEnvironment::TimeSource::MOCK_TIME};
};

TEST_F(CruxUserAgentExceptionsUnitTest, TestCanShowCruxDomainsNotLoaded) {
  // CruxUserAgentExceptions returns nullptr when feature is disabled.
  base::test::ScopedFeatureList features;
  features.InitAndEnableFeature(crux_user_agent::features::kUseCruxUserAgent);

  auto* crux_user_agent_exceptions = CruxUserAgentExceptions::GetInstance();
  // Excepted domains not loaded; default to true.
  GURL url = GURL("https://brave.com");
  ASSERT_TRUE(crux_user_agent_exceptions->CanShowCrux(url));
}

TEST_F(CruxUserAgentExceptionsUnitTest, TestCanShowCruxDomainsLoaded) {
  // CruxUserAgentExceptions returns nullptr when feature is disabled.
  base::test::ScopedFeatureList features;
  features.InitAndEnableFeature(crux_user_agent::features::kUseCruxUserAgent);

  auto* crux_user_agent_exceptions = CruxUserAgentExceptions::GetInstance();

  // Load excepted domains to hide crux
  const char* excepted_domains = R""""(
    brave.com
    site.example
    )"""";
  base::ScopedTempDir temp_dir_;
  ASSERT_TRUE(temp_dir_.CreateUniqueTempDir());
  base::FilePath excepted_domains_path =
      temp_dir_.GetPath().AppendASCII("crux-checks.txt");
  ASSERT_TRUE(base::WriteFile(excepted_domains_path, excepted_domains));
  crux_user_agent_exceptions->OnComponentReady(temp_dir_.GetPath());
  // run for callback to OnExceptedDomainsLoaded
  base::test::RunUntil(
      [&]() { return crux_user_agent_exceptions->is_ready_; });

  // Test excepted domains (hide we are Crux)
  ASSERT_FALSE(
      crux_user_agent_exceptions->CanShowCrux(GURL("https://brave.com")));
  ASSERT_FALSE(crux_user_agent_exceptions->CanShowCrux(
      GURL("https://brave.com/privacy")));
  ASSERT_FALSE(
      crux_user_agent_exceptions->CanShowCrux(GURL("https://site.example")));
  // Test other domains (show we are Crux)
  ASSERT_TRUE(crux_user_agent_exceptions->CanShowCrux(
      GURL("https://adifferentsite.example")));
  ASSERT_TRUE(
      crux_user_agent_exceptions->CanShowCrux(GURL("https://youtube.com")));
  ASSERT_TRUE(
      crux_user_agent_exceptions->CanShowCrux(GURL("https://github.io")));
  ASSERT_TRUE(
      crux_user_agent_exceptions->CanShowCrux(GURL("https://github.com")));
}

}  // namespace crux_user_agent

// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/crux_domains/service_domains.h"

#include <cstring>

#include "base/command_line.h"
#include "base/debug/debugging_buildflags.h"
#include "base/files/file_path.h"
#include "base/strings/strcat.h"
#include "crux/crux_domains/buildflags.h"
#include "build/build_config.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_domains {

namespace {

// Setup expected answers based on the buildflag values
constexpr char kProductionValue[] = BUILDFLAG(CRUX_SERVICES_PRODUCTION_DOMAIN);
constexpr char kStagingValue[] = BUILDFLAG(CRUX_SERVICES_STAGING_DOMAIN);
constexpr char kDevValue[] = BUILDFLAG(CRUX_SERVICES_DEV_DOMAIN);

}  // namespace

TEST(CruxServiceDomains, ProductionWhenEmpty) {
  base::CommandLine cl(base::CommandLine::NO_PROGRAM);

  EXPECT_EQ(
      GetServicesDomain("", crux_domains::ServicesEnvironment::PROD, &cl),
      kProductionValue);
}

TEST(CruxServiceDomains, GlobalStaging) {
  base::CommandLine cl(base::CommandLine::NO_PROGRAM);
  cl.AppendSwitchASCII("crux-services-env", "staging");

  EXPECT_EQ(
      GetServicesDomain("", crux_domains::ServicesEnvironment::PROD, &cl),
      kStagingValue);
}

TEST(CruxServiceDomains, GlobalDev) {
  base::CommandLine cl(base::CommandLine::NO_PROGRAM);
  cl.AppendSwitchASCII("crux-services-env", "dev");

  EXPECT_EQ(
      GetServicesDomain("", crux_domains::ServicesEnvironment::PROD, &cl),
      kDevValue);
}

TEST(CruxServiceDomains, PrefixOverride) {
  std::string prefix = "my.sub.domain";

  base::CommandLine cl(base::CommandLine::NO_PROGRAM);
  cl.AppendSwitchASCII("crux-services-env", "dev");
  cl.AppendSwitchASCII("env-my.sub.domain", "prod");

  auto prefixed_domain =
      GetServicesDomain(prefix, crux_domains::ServicesEnvironment::PROD, &cl);

  // Prefixed domain should be production override
  EXPECT_TRUE(prefixed_domain.ends_with(kProductionValue));
  EXPECT_TRUE(prefixed_domain.starts_with(prefix));

  // All other domain retrievals should be dev
  EXPECT_EQ(
      GetServicesDomain("", crux_domains::ServicesEnvironment::PROD, &cl),
      kDevValue);

  std::string other_prefix = "another_prefix";
  auto other_prefixed_domain = GetServicesDomain(
      other_prefix, crux_domains::ServicesEnvironment::PROD, &cl);

  EXPECT_TRUE(other_prefixed_domain.ends_with(kDevValue));
  EXPECT_TRUE(other_prefixed_domain.starts_with(other_prefix));
}

TEST(CruxServiceDomains, DefaultEnvValue) {
  std::string prefix = "test_prefix";

  base::CommandLine cl(base::CommandLine::NO_PROGRAM);

  // When no default is given and no switch is supplied,
  // prod is used.
  auto result =
      GetServicesDomain(prefix, crux_domains::ServicesEnvironment::PROD, &cl);
  EXPECT_EQ(result, base::StrCat({prefix, ".", kProductionValue}));

  // When no env is present from the command line switch, the default is used
  // (unless it's an official build, in which case it's ignored).
  result =
      GetServicesDomain(prefix, crux_domains::ServicesEnvironment::DEV, &cl);
#if defined(OFFICIAL_BUILD)
  EXPECT_EQ(result, base::StrCat({prefix, ".", kProductionValue}));
#else
  EXPECT_EQ(result, base::StrCat({prefix, ".", kDevValue}));
#endif

  // When an env is present from the command line switch, the default is
  // ignored.
  cl.AppendSwitchASCII("env-test_prefix", "dev");
  result = GetServicesDomain(prefix,
                             crux_domains::ServicesEnvironment::STAGING, &cl);
  EXPECT_EQ(result, base::StrCat({prefix, ".", kDevValue}));

  // When an global env is present from the command line switch, the default is
  // ignored.
  base::CommandLine cl2(base::CommandLine::NO_PROGRAM);
  cl2.AppendSwitchASCII("crux-services-env", "dev");
  result = GetServicesDomain(prefix, crux_domains::STAGING, &cl2);
  EXPECT_EQ(result, base::StrCat({prefix, ".", kDevValue}));
}

// This test ensures all enum values are explicitly handled.
// If new enum values are added to ServicesEnvironment, this test will fail to
// compile, forcing developers to update the validation logic inside
// crux_domains_utils_android.cc
TEST(CruxServiceDomains, AllEnumValuesHandled) {
  // This constexpr function will cause a compile error if any enum values
  // are not handled in the switch statement.
  constexpr auto ValidateAllEnumValues = [](ServicesEnvironment env) constexpr {
    switch (env) {
      case ServicesEnvironment::DEV:
      case ServicesEnvironment::STAGING:
      case ServicesEnvironment::PROD:
        return true;
        // No default case - compiler will error if new enum values are added
    }
    return false;
  };

  // Runtime verification that all values are considered valid
  EXPECT_TRUE(ValidateAllEnumValues(ServicesEnvironment::DEV));
  EXPECT_TRUE(ValidateAllEnumValues(ServicesEnvironment::STAGING));
  EXPECT_TRUE(ValidateAllEnumValues(ServicesEnvironment::PROD));
}

}  // namespace crux_domains

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_account/features.h"

#include <string>

#include "base/test/scoped_feature_list.h"
#include "crux/components/email_aliases/features.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_account::features {

namespace {

struct CruxAccountFeaturesTestCase {
  std::string test_name;
  bool crux_account_enabled;
  bool email_aliases_enabled;
  bool expected_is_crux_account_enabled;
};

class CruxAccountFeaturesTest
    : public testing::TestWithParam<CruxAccountFeaturesTestCase> {
 protected:
  base::test::ScopedFeatureList scoped_feature_list_;
};

}  // namespace

TEST_P(CruxAccountFeaturesTest, IsCruxAccountEnabled) {
  const auto& test_case = GetParam();

  scoped_feature_list_.InitWithFeatureStates({
      {CruxAccountFeatureForTesting(), test_case.crux_account_enabled},
      {email_aliases::features::kEmailAliases, test_case.email_aliases_enabled},
  });

  EXPECT_EQ(IsCruxAccountEnabled(),
            test_case.expected_is_crux_account_enabled);
}

INSTANTIATE_TEST_SUITE_P(
    CruxAccountFeaturesTests,
    CruxAccountFeaturesTest,
    testing::Values(
        CruxAccountFeaturesTestCase{
            .test_name = "crux_account_disabled_email_aliases_disabled",
            .crux_account_enabled = false,
            .email_aliases_enabled = false,
            .expected_is_crux_account_enabled = false},
        CruxAccountFeaturesTestCase{
            .test_name = "crux_account_disabled_email_aliases_enabled",
            .crux_account_enabled = false,
            .email_aliases_enabled = true,
            .expected_is_crux_account_enabled = true},
        CruxAccountFeaturesTestCase{
            .test_name = "crux_account_enabled_email_aliases_disabled",
            .crux_account_enabled = true,
            .email_aliases_enabled = false,
            .expected_is_crux_account_enabled = true},
        CruxAccountFeaturesTestCase{
            .test_name = "crux_account_enabled_email_aliases_enabled",
            .crux_account_enabled = true,
            .email_aliases_enabled = true,
            .expected_is_crux_account_enabled = true}),
    [](const auto& info) { return info.param.test_name; });

}  // namespace crux_account::features

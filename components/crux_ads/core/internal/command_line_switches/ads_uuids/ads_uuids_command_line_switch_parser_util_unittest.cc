/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/command_line_switches/ads_uuids/ads_uuids_command_line_switch_parser_util.h"

#include <string>
#include <vector>

#include "crux/components/crux_ads/core/internal/common/test/command_line_switch_test_info.h"
#include "crux/components/crux_ads/core/internal/common/test/command_line_switch_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/creatives/creative_ad_info.h"
#include "crux/components/crux_ads/core/internal/creatives/test/creative_ad_test_util.h"
#include "crux/components/crux_ads/core/internal/global_state/global_state.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

namespace {

struct ParamInfo final {
  test::CommandLineSwitchInfo command_line_switch;
  base::flat_map<std::string, bool> ads_uuids;
};

std::vector<ParamInfo> GetTestCases() {
  return {
      {.command_line_switch = {"ads",
                               "uuids=52ee5e5a-08ae-4295-9bfe-a2d802144c86"},
       .ads_uuids = {{"52ee5e5a-08ae-4295-9bfe-a2d802144c86", true}}},
      {.command_line_switch =
           {"ads",
            R"(uuids=52ee5e5a-08ae-4295-9bfe-a2d802144c86,123e4567-e89b-12d3-a456-426614174000)"},
       .ads_uuids = {{"52ee5e5a-08ae-4295-9bfe-a2d802144c86", true},
                     {"123e4567-e89b-12d3-a456-426614174000", true}}},
      {.command_line_switch = {"ads", "uuids="}, .ads_uuids = {}},
      {.command_line_switch = {"ads", ""}, .ads_uuids = {}},
      {.command_line_switch = {}, .ads_uuids = {}}};
}

}  // namespace

class CruxAdsUuidsCommandLineSwitchParserUtilTest
    : public test::TestBase,
      public ::testing::WithParamInterface<ParamInfo> {
 protected:
  void SetUpMocks() override {
    test::AppendCommandLineSwitches({GetParam().command_line_switch});
  }
};

TEST_P(CruxAdsUuidsCommandLineSwitchParserUtilTest,
       ParseAdsUuidsCommandLineSwitch) {
  // Act & Assert
  ASSERT_TRUE(GlobalState::HasInstance());
  CreativeAdInfo creative_ad =
      test::BuildCreativeAd(/*use_random_uuids=*/false);
  EXPECT_EQ(GetParam().ads_uuids, ParseAdsUuidsCommandLineSwitch());
}

std::string TestParamToString(
    const ::testing::TestParamInfo<ParamInfo>& test_param) {
  return test::ToString(test_param.param.command_line_switch);
}

INSTANTIATE_TEST_SUITE_P(,
                         CruxAdsUuidsCommandLineSwitchParserUtilTest,
                         ::testing::ValuesIn(GetTestCases()),
                         TestParamToString);

}  // namespace crux_ads

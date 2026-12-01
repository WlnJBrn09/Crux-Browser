/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_TEST_CAMPAIGN_CONVERSION_TEST_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_TEST_CAMPAIGN_CONVERSION_TEST_UTIL_H_

#include <string>

namespace base {
class TimeDelta;
}  // namespace base

namespace crux_ads {

struct CampaignConversionInfo;

namespace test {

CampaignConversionInfo BuildCampaignConversion(
    const std::string& campaign_id,
    const std::string& url_pattern,
    base::TimeDelta observation_window);
void BuildAndSaveCampaignConversion(const std::string& campaign_id,
                                    const std::string& url_pattern,
                                    base::TimeDelta observation_window);

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_TEST_CAMPAIGN_CONVERSION_TEST_UTIL_H_

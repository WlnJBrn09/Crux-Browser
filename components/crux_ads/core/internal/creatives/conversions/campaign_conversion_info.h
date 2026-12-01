/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_CAMPAIGN_CONVERSION_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_CAMPAIGN_CONVERSION_INFO_H_

#include <string>
#include <vector>

#include "base/time/time.h"

namespace crux_ads {

struct CampaignConversionInfo final {
  CampaignConversionInfo();

  CampaignConversionInfo(const CampaignConversionInfo&);
  CampaignConversionInfo& operator=(const CampaignConversionInfo&);

  CampaignConversionInfo(CampaignConversionInfo&&) noexcept;
  CampaignConversionInfo& operator=(CampaignConversionInfo&&) noexcept;

  ~CampaignConversionInfo();

  bool operator==(const CampaignConversionInfo&) const = default;

  [[nodiscard]] bool IsValid() const;

  std::string id;
  std::string url_pattern;
  base::TimeDelta observation_window;
  std::optional<base::Time> expire_at;
};

using CampaignConversionList = std::vector<CampaignConversionInfo>;

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CONVERSIONS_CAMPAIGN_CONVERSION_INFO_H_

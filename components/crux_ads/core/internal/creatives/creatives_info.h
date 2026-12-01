/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVES_INFO_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVES_INFO_H_

#include "crux/components/crux_ads/core/internal/creatives/conversions/campaign_conversion_info.h"
#include "crux/components/crux_ads/core/internal/creatives/new_tab_page_ads/creative_new_tab_page_ad_info.h"
#include "crux/components/crux_ads/core/internal/creatives/notification_ads/creative_notification_ad_info.h"

namespace crux_ads {

struct CreativesInfo final {
  CreativesInfo();

  CreativesInfo(const CreativesInfo&);
  CreativesInfo& operator=(const CreativesInfo&);

  CreativesInfo(CreativesInfo&&) noexcept;
  CreativesInfo& operator=(CreativesInfo&&) noexcept;

  ~CreativesInfo();

  CreativeNewTabPageAdList new_tab_page_ads;
  CreativeNotificationAdList notification_ads;

  CampaignConversionList conversions;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_CREATIVES_CREATIVES_INFO_H_

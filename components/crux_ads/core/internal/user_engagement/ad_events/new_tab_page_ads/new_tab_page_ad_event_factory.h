/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_NEW_TAB_PAGE_ADS_NEW_TAB_PAGE_AD_EVENT_FACTORY_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_NEW_TAB_PAGE_ADS_NEW_TAB_PAGE_AD_EVENT_FACTORY_H_

#include <memory>

#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/ad_event_interface.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

struct NewTabPageAdInfo;

class NewTabPageAdEventFactory final {
 public:
  // This class contains only static methods.
  NewTabPageAdEventFactory() = delete;
  NewTabPageAdEventFactory(const NewTabPageAdEventFactory&) = delete;
  NewTabPageAdEventFactory& operator=(const NewTabPageAdEventFactory&) = delete;

  static std::unique_ptr<AdEventInterface<NewTabPageAdInfo>> Build(
      mojom::NewTabPageAdEventType mojom_ad_event_type);
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_NEW_TAB_PAGE_ADS_NEW_TAB_PAGE_AD_EVENT_FACTORY_H_

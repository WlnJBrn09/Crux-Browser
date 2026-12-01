/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_MANAGER_OBSERVER_MOCK_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_MANAGER_OBSERVER_MOCK_H_

#include "crux/components/crux_ads/core/internal/history/ad_history_manager_observer.h"
#include "testing/gmock/include/gmock/gmock.h"

namespace crux_ads {

struct AdHistoryItemInfo;

class AdHistoryManagerObserverMock : public AdHistoryManagerObserver {
 public:
  AdHistoryManagerObserverMock();

  AdHistoryManagerObserverMock(const AdHistoryManagerObserverMock&) = delete;
  AdHistoryManagerObserverMock& operator=(const AdHistoryManagerObserverMock&) =
      delete;

  ~AdHistoryManagerObserverMock() override;

  MOCK_METHOD(void, OnDidAddAdHistoryItem, (const AdHistoryItemInfo&));
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_HISTORY_TEST_AD_HISTORY_MANAGER_OBSERVER_MOCK_H_

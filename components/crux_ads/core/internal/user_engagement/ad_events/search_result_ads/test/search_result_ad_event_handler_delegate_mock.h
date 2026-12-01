/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_SEARCH_RESULT_ADS_TEST_SEARCH_RESULT_AD_EVENT_HANDLER_DELEGATE_MOCK_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_SEARCH_RESULT_ADS_TEST_SEARCH_RESULT_AD_EVENT_HANDLER_DELEGATE_MOCK_H_

#include "crux/components/crux_ads/core/internal/user_engagement/ad_events/search_result_ads/search_result_ad_event_handler_delegate.h"
#include "testing/gmock/include/gmock/gmock.h"

namespace crux_ads {

class SearchResultAdEventHandlerDelegateMock
    : public SearchResultAdEventHandlerDelegate {
 public:
  SearchResultAdEventHandlerDelegateMock();

  SearchResultAdEventHandlerDelegateMock(
      const SearchResultAdEventHandlerDelegateMock&) = delete;
  SearchResultAdEventHandlerDelegateMock& operator=(
      const SearchResultAdEventHandlerDelegateMock&) = delete;

  ~SearchResultAdEventHandlerDelegateMock() override;

  MOCK_METHOD(void,
              OnDidFireSearchResultAdServedEvent,
              (const SearchResultAdInfo&));
  MOCK_METHOD(void,
              OnDidFireSearchResultAdViewedEvent,
              (const SearchResultAdInfo&));
  MOCK_METHOD(void,
              OnWillFireSearchResultAdClickedEvent,
              (const SearchResultAdInfo&));
  MOCK_METHOD(void,
              OnDidFireSearchResultAdClickedEvent,
              (const SearchResultAdInfo&));
  MOCK_METHOD(void,
              OnFailedToFireSearchResultAdEvent,
              (const SearchResultAdInfo&, mojom::SearchResultAdEventType));
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_AD_EVENTS_SEARCH_RESULT_ADS_TEST_SEARCH_RESULT_AD_EVENT_HANDLER_DELEGATE_MOCK_H_

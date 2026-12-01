/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_HISTORY_URL_PROVIDER_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_HISTORY_URL_PROVIDER_H_

#include "components/omnibox/browser/history_url_provider.h"

class CruxHistoryURLProvider : public HistoryURLProvider {
 public:
  using HistoryURLProvider::HistoryURLProvider;
  CruxHistoryURLProvider(const CruxHistoryURLProvider&) = delete;
  CruxHistoryURLProvider& operator=(const CruxHistoryURLProvider&) = delete;

  void Start(const AutocompleteInput& input, bool minimal_changes) override;

 private:
  ~CruxHistoryURLProvider() override;
};

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_HISTORY_URL_PROVIDER_H_

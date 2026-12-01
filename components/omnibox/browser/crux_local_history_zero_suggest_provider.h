// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_LOCAL_HISTORY_ZERO_SUGGEST_PROVIDER_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_LOCAL_HISTORY_ZERO_SUGGEST_PROVIDER_H_

#include "components/omnibox/browser/local_history_zero_suggest_provider.h"

class CruxLocalHistoryZeroSuggestProvider
    : public LocalHistoryZeroSuggestProvider {
 public:
  static CruxLocalHistoryZeroSuggestProvider* Create(
      AutocompleteProviderClient* client,
      AutocompleteProviderListener* listener);

  using LocalHistoryZeroSuggestProvider::LocalHistoryZeroSuggestProvider;

  CruxLocalHistoryZeroSuggestProvider(
      const CruxLocalHistoryZeroSuggestProvider&) = delete;
  CruxLocalHistoryZeroSuggestProvider& operator=(
      const CruxLocalHistoryZeroSuggestProvider&) = delete;

  void Start(const AutocompleteInput& input, bool minimal_changes) override;

 private:
  ~CruxLocalHistoryZeroSuggestProvider() override;
};

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_LOCAL_HISTORY_ZERO_SUGGEST_PROVIDER_H_

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SEARCH_PROVIDER_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SEARCH_PROVIDER_H_

#include <optional>
#include <string>

#include "base/auto_reset.h"
#include "crux/components/omnibox/buildflags/buildflags.h"
#include "components/omnibox/browser/search_provider.h"

class AutocompleteInput;
class AutocompleteProviderClient;
class AutocompleteProviderListener;

class CruxSearchProvider : public SearchProvider {
 public:
  CruxSearchProvider(AutocompleteProviderClient* client,
                      AutocompleteProviderListener* listener);
  CruxSearchProvider(const CruxSearchProvider&) = delete;
  CruxSearchProvider& operator=(const CruxSearchProvider&) = delete;

  void Start(const AutocompleteInput& input, bool minimal_changes) override;
  void DoHistoryQuery(bool minimal_changes) override;
  void UpdateMatches() override;
  bool IsQueryPotentiallyPrivate() const override;
  CruxSearchProvider* AsCruxSearchProvider() override;

  [[nodiscard]] base::AutoReset<bool> SetInputIsPastedFromClipboard(
      bool is_pasted);
  bool IsInputPastedFromClipboard() const;

 protected:
  ~CruxSearchProvider() override;

 private:
#if BUILDFLAG(ENABLE_STRICT_QUERY_CHECK_FOR_SEARCH_SUGGESTIONS)
  // Returns the answer when `input` is arithmetic we can evaluate exactly, and
  // the long-number check would withhold it from the suggest server.
  std::optional<std::u16string> MaybeEvaluateLocally(
      const AutocompleteInput& input) const;
#endif

  bool input_is_pasted_from_clipboard_ = false;

  // Set for the current input when we answered it ourselves. Computed in
  // `Start()` because `IsQueryPotentiallyPrivate()` reads it from within
  // `SearchProvider::Start()`.
  std::optional<std::u16string> calculator_answer_;
};

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_SEARCH_PROVIDER_H_

// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_LOCALHOST_FILTERS_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_LOCALHOST_FILTERS_PROVIDER_H_

#include <string>

#include "base/functional/callback.h"
#include "base/sequence_checker.h"
#include "crux/components/crux_shields/core/browser/ad_block_filters_provider.h"
#include "crux/components/crux_shields/core/browser/ad_block_filters_provider_manager.h"
#include "crux/components/crux_shields/core/common/adblock/rs/src/lib.rs.h"
#include "third_party/rust/cxx/v1/cxx.h"

namespace crux_shields {

class AdBlockLocalhostFiltersProvider : public AdBlockFiltersProvider {
 public:
  explicit AdBlockLocalhostFiltersProvider(
      AdBlockFiltersProviderManager* manager);
  ~AdBlockLocalhostFiltersProvider() override;
  AdBlockLocalhostFiltersProvider(const AdBlockLocalhostFiltersProvider&) =
      delete;
  AdBlockLocalhostFiltersProvider& operator=(
      const AdBlockLocalhostFiltersProvider&) = delete;

  std::string GetLocalhostFilters();
  bool UpdateLocalhostFilters(const std::string& localhost_filters);

  // AdBlockFiltersProvider
  void LoadFilterSet(
      base::OnceCallback<void(
          base::OnceCallback<void(rust::Box<adblock::FilterSet>*)>)>) override;

  std::string GetNameForDebugging() override;

 private:
  SEQUENCE_CHECKER(sequence_checker_);
};

}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_LOCALHOST_FILTERS_PROVIDER_H_

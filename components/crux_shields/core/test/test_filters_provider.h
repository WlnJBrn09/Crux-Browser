// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_TEST_TEST_FILTERS_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_TEST_TEST_FILTERS_PROVIDER_H_

#include <string>

#include "base/functional/callback.h"
#include "crux/components/crux_shields/core/browser/ad_block_filters_provider.h"
#include "crux/components/crux_shields/core/common/adblock/rs/src/lib.rs.h"
#include "third_party/rust/cxx/v1/cxx.h"

namespace crux_shields {

class AdBlockFiltersProviderManager;
class AdBlockService;

class TestFiltersProvider : public AdBlockFiltersProvider {
 public:
  explicit TestFiltersProvider(const std::string& rules);
  TestFiltersProvider(const std::string& rules,
                      bool engine_is_default,
                      uint8_t permission_mask = 0);
  ~TestFiltersProvider() override;

  void RegisterAsSourceProvider(AdBlockService* ad_block_service);
  void RegisterAsSourceProvider(AdBlockFiltersProviderManager* manager);

  void LoadFilterSet(
      base::OnceCallback<void(
          base::OnceCallback<void(rust::Box<adblock::FilterSet>*)>)>) override;

  void Initialize();
  bool IsInitialized() const override;

  std::string GetNameForDebugging() override;

  // Simulates a provider content change for testing.
  void SimulateUpdate() { NotifyObservers(engine_is_default_); }

 private:
  std::string rules_;
  uint8_t permission_mask_;
  bool is_initialized_;
};

}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_TEST_TEST_FILTERS_PROVIDER_H_

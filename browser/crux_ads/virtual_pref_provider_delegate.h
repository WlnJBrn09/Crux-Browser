/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ADS_VIRTUAL_PREF_PROVIDER_DELEGATE_H_
#define CRUX_BROWSER_CRUX_ADS_VIRTUAL_PREF_PROVIDER_DELEGATE_H_

#include <string>
#include <string_view>

#include "base/memory/raw_ref.h"
#include "crux/components/crux_ads/core/browser/virtual_pref/virtual_pref_provider.h"

class Profile;
class ProfileAttributesStorage;

namespace base {
class DictValue;
}  // namespace base

namespace crux_ads {

class VirtualPrefProviderDelegate final : public VirtualPrefProvider::Delegate {
 public:
  VirtualPrefProviderDelegate(
      Profile& profile,
      ProfileAttributesStorage& profile_attributes_storage);

  VirtualPrefProviderDelegate(const VirtualPrefProviderDelegate&) = delete;
  VirtualPrefProviderDelegate& operator=(const VirtualPrefProviderDelegate&) =
      delete;

  ~VirtualPrefProviderDelegate() override;

  // VirtualPrefProvider::Delegate:
  std::string_view GetChannel() const override;

  std::string GetDefaultSearchEngineName() const override;

  base::DictValue GetSerpMetrics() const override;

 private:
  const raw_ref<Profile> profile_;
  const raw_ref<ProfileAttributesStorage> profile_attributes_storage_;
};

}  // namespace crux_ads

#endif  // CRUX_BROWSER_CRUX_ADS_VIRTUAL_PREF_PROVIDER_DELEGATE_H_

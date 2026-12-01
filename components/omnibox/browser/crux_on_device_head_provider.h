// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_ON_DEVICE_HEAD_PROVIDER_H_
#define CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_ON_DEVICE_HEAD_PROVIDER_H_

#include "components/omnibox/browser/on_device_head_provider.h"

class CruxOnDeviceHeadProvider : public OnDeviceHeadProvider {
 public:
  static CruxOnDeviceHeadProvider* Create(
      AutocompleteProviderClient* client,
      AutocompleteProviderListener* listener);

  void Start(const AutocompleteInput& input, bool minimal_changes) override;

 protected:
  using OnDeviceHeadProvider::OnDeviceHeadProvider;
  ~CruxOnDeviceHeadProvider() override;
};

#endif  // CRUX_COMPONENTS_OMNIBOX_BROWSER_CRUX_ON_DEVICE_HEAD_PROVIDER_H_

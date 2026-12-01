/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_BROWSER_COMPONENT_UPDATER_RESOURCE_COMPONENT_OBSERVER_H_
#define CRUX_COMPONENTS_CRUX_ADS_BROWSER_COMPONENT_UPDATER_RESOURCE_COMPONENT_OBSERVER_H_

#include <string>

#include "base/observer_list_types.h"

namespace crux_ads {

class ResourceComponentObserver : public base::CheckedObserver {
 public:
  // Invoked when the resource for the given `id` has updated to
  // `manifest_version`.
  virtual void OnResourceComponentDidChange(const std::string& manifest_version,
                                            const std::string& id) = 0;

  // Invoked when the resource for the given `id` has been unregistered.
  virtual void OnDidUnregisterResourceComponent(const std::string& id) = 0;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_BROWSER_COMPONENT_UPDATER_RESOURCE_COMPONENT_OBSERVER_H_

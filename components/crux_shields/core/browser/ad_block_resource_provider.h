// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_RESOURCE_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_RESOURCE_PROVIDER_H_

#include "base/functional/callback.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "crux/components/crux_component_updater/browser/dat_file_util.h"
#include "crux/components/crux_shields/core/common/adblock/rs/src/lib.rs.h"

using crux_component_updater::DATFileDataBuffer;

namespace crux_shields {

// C++ type alias for rust CruxCoreResourceStorage.
using AdblockResourceStorageBox = rust::Box<adblock::CruxCoreResourceStorage>;

// Interface for any source that can load resource replacements into an adblock
// engine.
class AdBlockResourceProvider {
 public:
  class Observer : public base::CheckedObserver {
   public:
    virtual void OnResourcesLoaded(AdblockResourceStorageBox) = 0;
  };

  AdBlockResourceProvider();
  virtual ~AdBlockResourceProvider();

  void AddObserver(Observer* observer);
  void RemoveObserver(Observer* observer);

  virtual void LoadResources(
      base::OnceCallback<void(AdblockResourceStorageBox)>) = 0;

 protected:
  void NotifyResourcesLoaded(AdblockResourceStorageBox);

 private:
  base::ObserverList<Observer> observers_;
};

}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_BROWSER_AD_BLOCK_RESOURCE_PROVIDER_H_

/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_component_updater/browser/mock_on_demand_updater.h"

#include "crux/components/crux_component_updater/browser/crux_on_demand_updater.h"

namespace crux_component_updater {

MockOnDemandUpdater::MockOnDemandUpdater() {
  prev_on_demand_updater_ =
      CruxOnDemandUpdater::GetInstance()->RegisterOnDemandUpdater(false, this);
}

MockOnDemandUpdater::~MockOnDemandUpdater() {
  CruxOnDemandUpdater::GetInstance()->RegisterOnDemandUpdater(
      false, prev_on_demand_updater_);
}

}  // namespace crux_component_updater

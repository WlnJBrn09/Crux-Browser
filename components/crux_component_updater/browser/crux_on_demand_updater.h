/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_ON_DEMAND_UPDATER_H_
#define CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_ON_DEMAND_UPDATER_H_

#include <string>
#include <vector>

#include "base/component_export.h"
#include "base/functional/callback_helpers.h"
#include "components/component_updater/component_updater_service.h"

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

namespace crux_component_updater {

class COMPONENT_EXPORT(CRUX_COMPONENT_UPDATER) CruxOnDemandUpdater {
 public:
  static CruxOnDemandUpdater* GetInstance();

  CruxOnDemandUpdater(const CruxOnDemandUpdater&) = delete;
  CruxOnDemandUpdater& operator=(const CruxOnDemandUpdater&) = delete;

  component_updater::OnDemandUpdater* RegisterOnDemandUpdater(
      bool is_component_update_disabled,
      component_updater::OnDemandUpdater* on_demand_updater);

  // Install the component with the given id. If the component is already
  // installed, do nothing.
  void EnsureInstalled(
      const std::string& id,
      component_updater::Callback callback = base::DoNothing());

  void OnDemandUpdate(const std::string& id,
                      component_updater::OnDemandUpdater::Priority priority,
                      component_updater::Callback callback = base::DoNothing());

  void OnDemandUpdate(const std::vector<std::string>& ids,
                      component_updater::OnDemandUpdater::Priority priority,
                      component_updater::Callback callback = base::DoNothing());

  bool is_component_update_disabled() { return is_component_update_disabled_; }

 private:
  friend base::NoDestructor<CruxOnDemandUpdater>;
  CruxOnDemandUpdater();
  ~CruxOnDemandUpdater();

  raw_ptr<component_updater::OnDemandUpdater, DanglingUntriaged>
      on_demand_updater_ = nullptr;
  bool is_component_update_disabled_ = false;
};

}  // namespace crux_component_updater

#endif  // CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_ON_DEMAND_UPDATER_H_

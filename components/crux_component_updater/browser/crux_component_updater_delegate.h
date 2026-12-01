/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_UPDATER_DELEGATE_H_
#define CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_UPDATER_DELEGATE_H_

#include <cstdint>
#include <string>

#include "base/component_export.h"
#include "base/containers/span.h"
#include "base/functional/callback.h"
#include "base/memory/raw_ref.h"
#include "crux/components/crux_component_updater/browser/crux_component.h"
#include "crypto/sha2.h"

namespace base {
class SequencedTaskRunner;
}

namespace component_updater {
class ComponentUpdateService;
}

class PrefService;

namespace crux_component_updater {

class COMPONENT_EXPORT(CRUX_COMPONENT_UPDATER) CruxComponentUpdaterDelegate
    : public CruxComponent::Delegate {
 public:
  CruxComponentUpdaterDelegate(
      component_updater::ComponentUpdateService* updater,
      PrefService* local_state,
      const std::string& locale);
  CruxComponentUpdaterDelegate(const CruxComponentUpdaterDelegate&) = delete;
  CruxComponentUpdaterDelegate& operator=(
      const CruxComponentUpdaterDelegate&) = delete;
  ~CruxComponentUpdaterDelegate() override;

  using ComponentObserver = update_client::UpdateClient::Observer;
  // crux_component_updater::CruxComponent::Delegate implementation
  void Register(const std::string& component_name,
                base::span<const uint8_t, crypto::kSHA256Length>
                    component_public_key_sha256,
                base::OnceClosure registered_callback,
                crux_component_updater::CruxComponent::ReadyCallback
                    ready_callback) override;
  bool Unregister(const std::string& component_id) override;
  void EnsureInstalled(const std::string& component_id) override;

  void AddObserver(ComponentObserver* observer) override;
  void RemoveObserver(ComponentObserver* observer) override;

  scoped_refptr<base::SequencedTaskRunner> GetTaskRunner() override;

  const std::string& locale() const override;
  PrefService* local_state() override;

 private:
  const raw_ref<component_updater::ComponentUpdateService> component_updater_;
  const raw_ref<PrefService> local_state_;
  std::string locale_;
  scoped_refptr<base::SequencedTaskRunner> task_runner_;
};

}  // namespace crux_component_updater

#endif  // CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_CRUX_COMPONENT_UPDATER_DELEGATE_H_

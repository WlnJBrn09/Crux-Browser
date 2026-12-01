/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_component_updater/browser/crux_component_updater_delegate.h"

#include "base/task/sequenced_task_runner.h"
#include "base/task/thread_pool.h"
#include "crux/components/crux_component_updater/browser/crux_component_installer.h"
#include "crux/components/crux_component_updater/browser/crux_on_demand_updater.h"
#include "components/component_updater/component_updater_service.h"
#include "components/prefs/pref_service.h"

using crux_component_updater::CruxComponent;
using crux_component_updater::CruxOnDemandUpdater;
using component_updater::ComponentUpdateService;

namespace crux_component_updater {

namespace {

void RegisterComponent(
    component_updater::ComponentUpdateService* cus,
    const std::string& name,
    base::span<const uint8_t, crypto::kSHA256Length> public_key_sha256,
    base::OnceClosure registered_callback,
    CruxComponent::ReadyCallback ready_callback) {
  auto installer = base::MakeRefCounted<component_updater::ComponentInstaller>(
      std::make_unique<CruxComponentInstallerPolicy>(
          name, public_key_sha256, std::move(ready_callback)));
  installer->Register(cus, std::move(registered_callback));
}

}  // namespace

CruxComponentUpdaterDelegate::CruxComponentUpdaterDelegate(
    ComponentUpdateService* component_updater,
    PrefService* local_state,
    const std::string& locale)
    : component_updater_(
          raw_ref<ComponentUpdateService>::from_ptr(component_updater)),
      local_state_(raw_ref<PrefService>::from_ptr(local_state)),
      locale_(locale),
      task_runner_(base::ThreadPool::CreateSequencedTaskRunner(
          {base::MayBlock(), base::TaskPriority::USER_BLOCKING,
           base::TaskShutdownBehavior::SKIP_ON_SHUTDOWN})) {}

CruxComponentUpdaterDelegate::~CruxComponentUpdaterDelegate() = default;

void CruxComponentUpdaterDelegate::Register(
    const std::string& component_name,
    base::span<const uint8_t, crypto::kSHA256Length>
        component_public_key_sha256,
    base::OnceClosure registered_callback,
    CruxComponent::ReadyCallback ready_callback) {
  if (!CruxOnDemandUpdater::GetInstance()->is_component_update_disabled()) {
    RegisterComponent(base::to_address(component_updater_), component_name,
                      component_public_key_sha256,
                      std::move(registered_callback),
                      std::move(ready_callback));
  }
}

bool CruxComponentUpdaterDelegate::Unregister(
    const std::string& component_id) {
  return component_updater_->UnregisterComponent(component_id);
}

void CruxComponentUpdaterDelegate::EnsureInstalled(
    const std::string& component_id) {
  CruxOnDemandUpdater::GetInstance()->EnsureInstalled(component_id);
}

void CruxComponentUpdaterDelegate::AddObserver(ComponentObserver* observer) {
  component_updater_->AddObserver(observer);
}

void CruxComponentUpdaterDelegate::RemoveObserver(
    ComponentObserver* observer) {
  component_updater_->RemoveObserver(observer);
}

scoped_refptr<base::SequencedTaskRunner>
CruxComponentUpdaterDelegate::GetTaskRunner() {
  return task_runner_;
}

const std::string& CruxComponentUpdaterDelegate::locale() const {
  return locale_;
}

PrefService* CruxComponentUpdaterDelegate::local_state() {
  return base::to_address(local_state_);
}

}  // namespace crux_component_updater

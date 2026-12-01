/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_component_updater/browser/crux_component.h"

#include <utility>

#include "base/check.h"
#include "base/functional/bind.h"
#include "base/logging.h"
#include "base/task/sequenced_task_runner.h"
#include "components/crx_file/id_util.h"

namespace crux_component_updater {

CruxComponent::CruxComponent(Delegate* delegate)
    : delegate_(delegate),
      weak_factory_(this) {}

CruxComponent::~CruxComponent() = default;

void CruxComponent::Register(const std::string& component_name,
                              base::span<const uint8_t, crypto::kSHA256Length>
                                  component_public_key_sha256) {
  component_name_ = component_name;
  component_id_ =
      crx_file::id_util::GenerateIdFromHash(component_public_key_sha256);
  VLOG(2) << "register component: " << component_id_;

  auto registered_callback = base::BindOnce(
      &CruxComponent::OnComponentRegistered, delegate_, component_id_);
  auto ready_callback =
      base::BindRepeating(&CruxComponent::OnComponentReadyInternal,
                          weak_factory_.GetWeakPtr(), component_id_);

  delegate_->Register(component_name_, component_public_key_sha256,
                      std::move(registered_callback), ready_callback);
}

bool CruxComponent::Unregister() {
  VLOG(2) << "unregister component: " << component_id_;
  return delegate_->Unregister(component_id_);
}

scoped_refptr<base::SequencedTaskRunner> CruxComponent::GetTaskRunner() {
  return delegate_->GetTaskRunner();
}

void CruxComponent::AddObserver(ComponentObserver* observer) {
  DCHECK(delegate_);
  delegate_->AddObserver(observer);
}

void CruxComponent::RemoveObserver(ComponentObserver* observer) {
  DCHECK(delegate_);
  delegate_->RemoveObserver(observer);
}

void CruxComponent::OnComponentReadyInternal(
    const std::string& component_id,
    const base::FilePath& install_dir,
    const std::string& manifest) {
  VLOG(2) << "component ready: " << manifest;
  OnComponentReady(component_id, install_dir, manifest);
}

void CruxComponent::OnComponentReady(
    const std::string& component_id,
    const base::FilePath& install_dir,
    const std::string& manifest) {}

// static
void CruxComponent::OnComponentRegistered(
    Delegate* delegate,
    const std::string& component_id) {
  VLOG(2) << "component registered: " << component_id;
  delegate->EnsureInstalled(component_id);
}

CruxComponent::Delegate* CruxComponent::delegate() {
  return delegate_;
}

}  // namespace crux_component_updater

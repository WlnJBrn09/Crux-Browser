/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_settings_handler_impl.h"

#include <utility>

#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/crux_origin/crux_origin_utils.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "build/build_config.h"

namespace crux_origin {

CruxOriginSettingsHandlerImpl::CruxOriginSettingsHandlerImpl(
    CruxOriginService* crux_origin_service)
    : crux_origin_service_(crux_origin_service) {
  CHECK(crux_origin_service_);
}

CruxOriginSettingsHandlerImpl::~CruxOriginSettingsHandlerImpl() = default;

void CruxOriginSettingsHandlerImpl::BindInterface(
    mojo::PendingReceiver<mojom::CruxOriginSettingsHandler> receiver) {
  receiver_.reset();
  receiver_.Bind(std::move(receiver));
}

void CruxOriginSettingsHandlerImpl::IsCruxOriginUser(
    IsCruxOriginUserCallback callback) {
#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  std::move(callback).Run(true);
#else
  if (!crux_origin::IsCruxOriginFeatureEnabled()) {
    std::move(callback).Run(false);
    return;
  }
  crux_origin_service_->CheckPurchaseState(std::move(callback));
#endif
}

void CruxOriginSettingsHandlerImpl::RefreshPurchaseState(
    RefreshPurchaseStateCallback callback) {
#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  std::move(callback).Run(true);
#else
  if (!crux_origin::IsCruxOriginFeatureEnabled()) {
    std::move(callback).Run(false);
    return;
  }
  crux_origin_service_->CheckPurchaseState(std::move(callback));
#endif
}

void CruxOriginSettingsHandlerImpl::IsPolicyControlledByCruxOrigin(
    const std::string& policy_key,
    IsPolicyControlledByCruxOriginCallback callback) {
  bool is_controlled =
      crux_origin_service_->IsPolicyControlledByCruxOrigin(policy_key);
  std::move(callback).Run(is_controlled);
}

void CruxOriginSettingsHandlerImpl::GetPolicyValue(
    const std::string& policy_key,
    GetPolicyValueCallback callback) {
  if (!crux_origin::IsCruxOriginPurchased()) {
    std::move(callback).Run(std::nullopt);
    return;
  }

  std::optional<bool> value = crux_origin_service_->GetPolicyValue(policy_key);
  std::move(callback).Run(value);
}

void CruxOriginSettingsHandlerImpl::SetPolicyValue(
    const std::string& policy_key,
    bool value,
    SetPolicyValueCallback callback) {
  if (!crux_origin::IsCruxOriginPurchased()) {
    std::move(callback).Run(false);
    return;
  }

  bool success = crux_origin_service_->SetPolicyValue(policy_key, value);
  std::move(callback).Run(success);
}

void CruxOriginSettingsHandlerImpl::GetNeedsRestart(
    GetNeedsRestartCallback callback) {
  std::move(callback).Run(crux_origin_service_->NeedsRestart());
}

void CruxOriginSettingsHandlerImpl::ProceedFree(ProceedFreeCallback callback) {
#if BUILDFLAG(IS_LINUX)
  crux_origin_service_->AcceptFreeTier();
  std::move(callback).Run(true);
#else
  std::move(callback).Run(false);
#endif
}

}  // namespace crux_origin

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/renderer/crux_render_thread_observer.h"

#include <utility>

#include "base/no_destructor.h"
#include "third_party/blink/public/common/associated_interfaces/associated_interface_registry.h"

namespace {

crux::mojom::DynamicParams* GetDynamicConfigParams() {
  static base::NoDestructor<crux::mojom::DynamicParams> dynamic_params;
  return dynamic_params.get();
}

}  // namespace

CruxRenderThreadObserver::CruxRenderThreadObserver() = default;

CruxRenderThreadObserver::~CruxRenderThreadObserver() = default;

// static
const crux::mojom::DynamicParams&
CruxRenderThreadObserver::GetDynamicParams() {
  return *GetDynamicConfigParams();
}

void CruxRenderThreadObserver::RegisterMojoInterfaces(
    blink::AssociatedInterfaceRegistry* associated_interfaces) {
  associated_interfaces->AddInterface<crux::mojom::CruxRendererConfiguration>(
      base::BindRepeating(
          &CruxRenderThreadObserver::OnRendererConfigurationAssociatedRequest,
          base::Unretained(this)));
}

void CruxRenderThreadObserver::UnregisterMojoInterfaces(
    blink::AssociatedInterfaceRegistry* associated_interfaces) {
  associated_interfaces->RemoveInterface(
      crux::mojom::CruxRendererConfiguration::Name_);
}

void CruxRenderThreadObserver::OnRendererConfigurationAssociatedRequest(
    mojo::PendingAssociatedReceiver<crux::mojom::CruxRendererConfiguration>
        receiver) {
  renderer_configuration_receivers_.Add(this, std::move(receiver));
}

void CruxRenderThreadObserver::SetInitialConfiguration(
    bool is_tor_process,
    bool is_crux_wallet_available,
    bool is_backup_results_process) {
  is_tor_process_ = is_tor_process;
  is_backup_results_process_ = is_backup_results_process;
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  is_crux_wallet_available_ = is_crux_wallet_available;
#endif
}

void CruxRenderThreadObserver::SetConfiguration(
    crux::mojom::DynamicParamsPtr params) {
  *GetDynamicConfigParams() = std::move(*params);
}

bool CruxRenderThreadObserver::IsOnionAllowed() const {
  return is_tor_process_;
}

bool CruxRenderThreadObserver::IsBackupResultsProcess() const {
  return is_backup_results_process_;
}

#if BUILDFLAG(ENABLE_CRUX_WALLET)
bool CruxRenderThreadObserver::IsCruxWalletAvailable() const {
  return is_crux_wallet_available_;
}
#endif

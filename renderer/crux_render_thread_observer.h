/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_RENDERER_CRUX_RENDER_THREAD_OBSERVER_H_
#define CRUX_RENDERER_CRUX_RENDER_THREAD_OBSERVER_H_

#include "crux/common/crux_renderer_configuration.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "content/public/renderer/render_thread_observer.h"
#include "mojo/public/cpp/bindings/associated_receiver_set.h"
#include "mojo/public/cpp/bindings/pending_associated_receiver.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace blink {
class AssociatedInterfaceRegistry;
}

class CruxRenderThreadObserver
    : public content::RenderThreadObserver,
      public crux::mojom::CruxRendererConfiguration {
 public:
  CruxRenderThreadObserver(const CruxRenderThreadObserver&) = delete;
  CruxRenderThreadObserver& operator=(const CruxRenderThreadObserver&) =
      delete;
  CruxRenderThreadObserver();
  ~CruxRenderThreadObserver() override;

  bool IsOnionAllowed() const;
  bool IsBackupResultsProcess() const;

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  bool IsCruxWalletAvailable() const;
#endif

  // Return the dynamic parameters - those that may change while the
  // render process is running.
  static const crux::mojom::DynamicParams& GetDynamicParams();

 private:
  // content::RenderThreadObserver:
  void RegisterMojoInterfaces(
      blink::AssociatedInterfaceRegistry* associated_interfaces) override;
  void UnregisterMojoInterfaces(
      blink::AssociatedInterfaceRegistry* associated_interfaces) override;

  // crux::mojom::CruxRendererConfiguration:
  void SetInitialConfiguration(bool is_tor_process,
                               bool is_crux_wallet_available,
                               bool is_backup_results_process) override;
  void SetConfiguration(crux::mojom::DynamicParamsPtr params) override;

  void OnRendererConfigurationAssociatedRequest(
      mojo::PendingAssociatedReceiver<crux::mojom::CruxRendererConfiguration>
          receiver);

  bool is_tor_process_ = false;
  bool is_backup_results_process_ = false;
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  bool is_crux_wallet_available_ = false;
#endif
  mojo::AssociatedReceiverSet<crux::mojom::CruxRendererConfiguration>
      renderer_configuration_receivers_;
};

#endif  // CRUX_RENDERER_CRUX_RENDER_THREAD_OBSERVER_H_

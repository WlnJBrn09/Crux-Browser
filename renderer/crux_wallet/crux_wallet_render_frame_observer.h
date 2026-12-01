/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_RENDERER_CRUX_WALLET_CRUX_WALLET_RENDER_FRAME_OBSERVER_H_
#define CRUX_RENDERER_CRUX_WALLET_CRUX_WALLET_RENDER_FRAME_OBSERVER_H_

#include "crux/common/crux_renderer_configuration.mojom.h"
#include "content/public/renderer/render_frame.h"
#include "content/public/renderer/render_frame_observer.h"

namespace crux_wallet {

class CruxWalletRenderFrameObserver : public content::RenderFrameObserver {
 public:
  using GetDynamicParamsCallback =
      base::RepeatingCallback<const crux::mojom::DynamicParams&()>;

  explicit CruxWalletRenderFrameObserver(
      content::RenderFrame* render_frame,
      GetDynamicParamsCallback get_dynamic_params_callback);
  ~CruxWalletRenderFrameObserver() override;

  // RenderFrameObserver implementation.
  void DidClearWindowObject() override;

 private:
  // RenderFrameObserver implementation.
  void OnDestruct() override;

  bool CanCreateProviders();

  GetDynamicParamsCallback get_dynamic_params_callback_;
};

}  // namespace crux_wallet

#endif  // CRUX_RENDERER_CRUX_WALLET_CRUX_WALLET_RENDER_FRAME_OBSERVER_H_

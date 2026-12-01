/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/hid/crux_hid_delegate.h"

#include <utility>
#include <vector>

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "content/public/browser/render_frame_host.h"
#include "third_party/blink/public/mojom/hid/hid.mojom.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_hid_chooser.h"
#endif

CruxHidDelegate::CruxHidDelegate() = default;
CruxHidDelegate::~CruxHidDelegate() = default;

std::unique_ptr<content::HidChooser> CruxHidDelegate::RunChooser(
    content::RenderFrameHost* render_frame_host,
    std::vector<blink::mojom::HidDeviceFilterPtr> filters,
    std::vector<blink::mojom::HidDeviceFilterPtr> exclusion_filters,
    content::HidChooser::Callback callback) {
  DCHECK(render_frame_host);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (CruxWalletHidChooser::IsLedgerSubframeOfCruxWallet(render_frame_host)) {
    return std::make_unique<CruxWalletHidChooser>(
        render_frame_host, std::move(filters), std::move(exclusion_filters),
        std::move(callback));
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  return ChromeHidDelegate::RunChooser(render_frame_host, std::move(filters),
                                       std::move(exclusion_filters),
                                       std::move(callback));
}

bool CruxHidDelegate::AllowRequestDeviceWithoutTransientActivation(
    content::RenderFrameHost* render_frame_host) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Mirrors the renderer-side check in `CruxContentSettingsAgentImpl::
  // AllowHidRequestDeviceWithoutTransientActivation()`.
  if (CruxWalletHidChooser::IsLedgerSubframeOfCruxWallet(render_frame_host)) {
    return true;
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  return ChromeHidDelegate::AllowRequestDeviceWithoutTransientActivation(
      render_frame_host);
}

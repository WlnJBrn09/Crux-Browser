/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_education/crux_education_page_delegate_desktop.h"

#include "base/check.h"
#include "base/types/to_address.h"
#include "crux/browser/ui/crux_vpn/crux_vpn_controller.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/ui/crux_rewards/rewards_panel_coordinator.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "chrome/browser/ui/side_panel/side_panel_entry.h"
#include "chrome/browser/ui/side_panel/side_panel_ui.h"
#endif

namespace crux_education {

CruxEducationPageDelegateDesktop::CruxEducationPageDelegateDesktop(
    BrowserWindowInterface& window_interface)
    : window_interface_(window_interface) {}

CruxEducationPageDelegateDesktop::~CruxEducationPageDelegateDesktop() =
    default;

void CruxEducationPageDelegateDesktop::OpenURL(
    const GURL& url,
    ui::mojom::WindowOpenDisposition disposition) {
  window_interface_->OpenGURL(url, disposition);
}

void CruxEducationPageDelegateDesktop::OpenRewardsPanel() {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  auto* panel_coordinator = crux_rewards::RewardsPanelCoordinator::From(
      base::to_address(window_interface_));
  if (panel_coordinator) {
    panel_coordinator->OpenRewardsPanel();
  }
#endif
}

void CruxEducationPageDelegateDesktop::OpenVPNPanel() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
  CruxVPNController::From(base::to_address(window_interface_))
      ->ShowCruxVPNBubble(/* show_select */ false);
#endif
}

#if BUILDFLAG(ENABLE_AI_CHAT)
void CruxEducationPageDelegateDesktop::OpenAIChat() {
  SidePanelUI::From(base::to_address(window_interface_))
      ->Show(SidePanelEntry::Key(SidePanelEntryId::kChatUI));
}
#endif

}  // namespace crux_education

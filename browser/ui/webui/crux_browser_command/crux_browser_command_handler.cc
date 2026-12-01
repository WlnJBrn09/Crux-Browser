/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// based on //chrome/browser/ui/webui/browser_command/browser_command_handler.cc

#include "crux/browser/ui/webui/crux_browser_command/crux_browser_command_handler.h"

#include <algorithm>

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_education/education_urls.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/vpn_utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

namespace {

#if BUILDFLAG(ENABLE_CRUX_WALLET)
bool CanShowWalletOnboarding(Profile* profile) {
  return crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
             profile) != nullptr;
}
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

bool CanShowRewardsOnboarding(Profile* profile) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  return crux_rewards::RewardsServiceFactory::GetForProfile(profile) !=
         nullptr;
#else
  return false;
#endif
}

bool CanShowVPNBubble(Profile* profile) {
#if BUILDFLAG(ENABLE_CRUX_VPN)
  return crux_vpn::IsAllowedForContext(profile);
#else
  return false;
#endif
}

#if BUILDFLAG(ENABLE_AI_CHAT)
bool CanShowAIChat(Profile* profile) {
  return ai_chat::AIChatServiceFactory::GetForBrowserContext(profile) !=
         nullptr;
}
#endif

}  // namespace

CruxBrowserCommandHandler::CruxBrowserCommandHandler(
    mojo::PendingReceiver<
        crux_browser_command::mojom::CruxBrowserCommandHandler>
        pending_page_handler,
    Profile* profile,
    std::vector<crux_browser_command::mojom::Command> supported_commands,
    std::unique_ptr<Delegate> delegate)
    : profile_(profile),
      supported_commands_(supported_commands),
      delegate_(std::move(delegate)),
      page_handler_(this, std::move(pending_page_handler)) {}

CruxBrowserCommandHandler::~CruxBrowserCommandHandler() = default;

void CruxBrowserCommandHandler::CanExecuteCommand(
    crux_browser_command::mojom::Command command_id,
    CanExecuteCommandCallback callback) {
  if (!std::ranges::contains(supported_commands_, command_id)) {
    std::move(callback).Run(false);
    return;
  }

  bool can_execute = false;
  switch (command_id) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case crux_browser_command::mojom::Command::kOpenWalletOnboarding:
      can_execute = CanShowWalletOnboarding(profile_);
      break;
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
    case crux_browser_command::mojom::Command::kOpenRewardsOnboarding:
      can_execute = CanShowRewardsOnboarding(profile_);
      break;
    case crux_browser_command::mojom::Command::kOpenVPNOnboarding:
      can_execute = CanShowVPNBubble(profile_);
      break;
#if BUILDFLAG(ENABLE_AI_CHAT)
    case crux_browser_command::mojom::Command::kOpenAIChat:
      can_execute = CanShowAIChat(profile_);
      break;
#endif
  }
  std::move(callback).Run(can_execute);
}

void CruxBrowserCommandHandler::ExecuteCommand(
    crux_browser_command::mojom::Command command_id,
    ExecuteCommandCallback callback) {
  if (!std::ranges::contains(supported_commands_, command_id)) {
    std::move(callback).Run(false);
    return;
  }

  switch (command_id) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case crux_browser_command::mojom::Command::kOpenWalletOnboarding:
      delegate_->OpenURL(GURL(kCruxUIWalletURL),
                         ui::mojom::WindowOpenDisposition::kNewForegroundTab);
      break;
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
    case crux_browser_command::mojom::Command::kOpenRewardsOnboarding:
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      delegate_->OpenRewardsPanel();
      break;
#else
      std::move(callback).Run(false);
      return;
#endif
    case crux_browser_command::mojom::Command::kOpenVPNOnboarding:
#if BUILDFLAG(ENABLE_CRUX_VPN)
      delegate_->OpenVPNPanel();
      break;
#else
      std::move(callback).Run(false);
      return;
#endif
#if BUILDFLAG(ENABLE_AI_CHAT)
    case crux_browser_command::mojom::Command::kOpenAIChat:
      delegate_->OpenAIChat();
      break;
#endif
  }

  std::move(callback).Run(true);
}

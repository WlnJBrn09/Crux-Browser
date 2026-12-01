/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/browser_window/internal/crux_browser_window_features.h"

#include <memory>

#include "base/check_deref.h"
#include "base/containers/flat_map.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/types/to_address.h"
#include "base/unguessable_token.h"
#include "crux/browser/ui/screenshot/screenshot_controller.h"
#include "crux/browser/ui/sidebar/sidebar_controller.h"
#include "crux/browser/ui/sidebar/sidebar_utils.h"
#include "crux/browser/ui/tabs/public/before_unload_ignore_controller.h"
#include "crux/browser/ui/tabs/public/closing_last_tab_controller.h"
#include "crux/browser/ui/tabs/public/tab_cycling_controller.h"
#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"
#include "crux/browser/ui/tabs/tree_tab_session_manager.h"
#include "crux/browser/ui/views/animations/web_panel_animations.h"
#include "crux/browser/ui/views/crux_help_bubble/shields_help_bubble_controller.h"
#include "crux/browser/ui/views/frame/crux_non_client_hit_test_helper.h"
#include "crux/browser/ui/views/page_info/crux_shields_ui_contents_cache.h"
#include "crux/browser/ui/views/toolbar/screenshot_preview_dialog.h"
#include "crux/browser/ui/views/workspaces/workspaces_bubble_controller.h"
#include "crux/browser/ui/window_closing_confirm/window_closing_confirm_controller.h"
#include "crux/browser/workspaces/features.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/tab_group_sync/tab_group_sync_service_factory.h"
#include "chrome/browser/ui/animation/browser_animation_controller.h"
#include "chrome/browser/ui/browser_window/public/browser_window_features.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/exclusive_access/exclusive_access_manager.h"
#include "chrome/browser/ui/exclusive_access/fullscreen_controller.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "printing/buildflags/buildflags.h"
#include "ui/gfx/native_ui_types.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/browser/ui/crux_rewards/rewards_panel_coordinator.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/ui/crux_vpn/crux_vpn_controller.h"
#endif

#if BUILDFLAG(ENABLE_PRINT_PREVIEW)
#include "crux/browser/screenshot/print_preview_extractor_factory.h"
#include "chrome/browser/ui/webui/print_preview/print_preview_ui.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/browser/ui/email_aliases/email_aliases_controller.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/browser/ui/views/side_panel/playlist/playlist_side_panel_coordinator.h"
#include "crux/components/playlist/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_service_factory.h"
#include "crux/browser/ui/views/side_panel/ai_chat/ai_chat_side_panel_tab_transfer_bridge.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

CruxBrowserWindowFeatures::CruxBrowserWindowFeatures(
    BrowserWindowInterface& browser)
    : browser_(browser) {}

CruxBrowserWindowFeatures::~CruxBrowserWindowFeatures() = default;

// static
ui::UserDataFactoryWithOwner<BrowserWindowInterface>&
CruxBrowserWindowFeatures::GetUserDataFactory() {
  return BrowserWindowFeatures::GetUserDataFactory();
}

void CruxBrowserWindowFeatures::Init() {
  auto* profile = browser_->GetProfile();

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  if (crux_rewards::RewardsServiceFactory::GetForProfile(profile)) {
    rewards_panel_coordinator_ =
        GetUserDataFactory()
            .CreateInstance<crux_rewards::RewardsPanelCoordinator>(
                *browser_, base::to_address(browser_));
  }
#endif

  crux_shields_ui_contents_cache_ =
      GetUserDataFactory().CreateInstance<CruxShieldsUIContentsCache>(
          *browser_, browser_->GetUnownedUserDataHost());

  window_closing_confirm_controller_ =
      GetUserDataFactory().CreateInstance<WindowClosingConfirmController>(
          *browser_, *browser_);

  closing_last_tab_controller_ =
      GetUserDataFactory().CreateInstance<ClosingLastTabController>(*browser_,
                                                                    *browser_);

  before_unload_ignore_controller_ =
      GetUserDataFactory().CreateInstance<BeforeUnloadIgnoreController>(
          *browser_, *browser_);

  crux_non_client_hit_test_helper_ =
      GetUserDataFactory().CreateInstance<CruxNonClientHitTestHelper>(
          *browser_, browser_->GetUnownedUserDataHost());

  if (base::FeatureList::IsEnabled(tabs::kCruxTreeTab) &&
      browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL) {
    tree_tab_session_manager_ =
        GetUserDataFactory().CreateInstance<TreeTabSessionManager>(
            *browser_, browser_->GetUnownedUserDataHost(), profile,
            browser_->GetTabStripModel(), browser_->GetSessionID());
  }

  if (sidebar::IsWebPanelFeatureEnabled()) {
    BrowserAnimationController::From(base::to_address(browser_))
        ->AddAnimationProvider(std::make_unique<WebPanelAnimations>());
  }

  // Created before the window, as `CruxBrowserView` hands the sidebar its view
  // and the side panel registers the Playlist entry while they are built.
  if (sidebar::CanUseSidebar(base::to_address(browser_))) {
    sidebar_controller_ =
        GetUserDataFactory().CreateInstance<sidebar::SidebarController>(
            *browser_, base::to_address(browser_), profile);
#if BUILDFLAG(ENABLE_PLAYLIST)
    if (playlist::IsPlaylistAllowed(profile->GetPrefs())) {
      playlist_side_panel_coordinator_ =
          GetUserDataFactory().CreateInstance<PlaylistSidePanelCoordinator>(
              *browser_, base::to_address(browser_), profile);
    }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)
  }
}

void CruxBrowserWindowFeatures::InitPostWindowConstruction() {
  // WebUI browser windows have none of the views UI these features drive.
  if (!BrowserView::GetBrowserViewForBrowser(base::to_address(browser_))) {
    return;
  }

  // The fullscreen controller only exists once the window is constructed.
  CHECK_DEREF(VerticalTabController::From(base::to_address(browser_)))
      .ListenFullscreenChanges(
          *CHECK_DEREF(ExclusiveAccessManager::From(base::to_address(browser_)))
               .fullscreen_controller());

  shields_help_bubble_controller_ =
      GetUserDataFactory().CreateInstance<ShieldsHelpBubbleController>(
          *browser_, *browser_);

  tab_cycling_controller_ =
      GetUserDataFactory().CreateInstance<TabCyclingController>(*browser_,
                                                                *browser_);

#if BUILDFLAG(ENABLE_CRUX_VPN)
  crux_vpn_controller_ =
      GetUserDataFactory().CreateInstance<CruxVPNController>(*browser_,
                                                              *browser_);
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  if (email_aliases::features::IsEmailAliasesEnabled()) {
    if (auto* email_aliases_service =
            email_aliases::EmailAliasesServiceFactory::GetServiceForProfile(
                browser_->GetProfile())) {
      email_aliases_controller_ =
          GetUserDataFactory()
              .CreateInstance<email_aliases::EmailAliasesController>(
                  *browser_, *browser_, email_aliases_service);
    }
  }
#endif

#if BUILDFLAG(ENABLE_PRINT_PREVIEW)
  {
    auto extractor =
        screenshot::CreatePrintPreviewExtractor(base::BindRepeating(
            []() -> base::flat_map<base::UnguessableToken, int>& {
              return printing::PrintPreviewUI::GetPrintPreviewUIRequestIdMap();
            }));
    screenshot_controller_ =
        GetUserDataFactory().CreateInstance<screenshot::ScreenshotController>(
            *browser_, browser_->GetUnownedUserDataHost(),
            browser_->GetProfile(),
            base::BindRepeating(
                [](BrowserWindowInterface* browser) -> gfx::NativeWindow {
                  return browser->GetWindow()->GetNativeWindow();
                },
                base::to_address(browser_)),
            base::BindRepeating(&screenshot::ShowScreenshotPreviewDialog),
            std::move(extractor));
  }
#else
  screenshot_controller_ =
      GetUserDataFactory().CreateInstance<screenshot::ScreenshotController>(
          *browser_, browser_->GetUnownedUserDataHost(), browser_->GetProfile(),
          base::BindRepeating(
              [](BrowserWindowInterface* browser) -> gfx::NativeWindow {
                return browser->GetWindow()->GetNativeWindow();
              },
              base::to_address(browser_)),
          base::BindRepeating(&screenshot::ShowScreenshotPreviewDialog));
#endif

  if (base::FeatureList::IsEnabled(features::kWorkspaces) &&
      browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL) {
    workspaces_bubble_controller_ =
        GetUserDataFactory().CreateInstance<WorkspacesBubbleController>(
            *browser_, browser_->GetUnownedUserDataHost());
  }

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (base::FeatureList::IsEnabled(
          ai_chat::features::kAIChatMoveFullPageToSidePanel) &&
      browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL &&
      ai_chat::AIChatServiceFactory::GetForBrowserContext(
          browser_->GetProfile())) {
    ai_chat_side_panel_tab_transfer_bridge_ =
        GetUserDataFactory().CreateInstance<AIChatSidePanelTabTransferBridge>(
            *browser_, base::to_address(browser_));
  }
#endif
}

void CruxBrowserWindowFeatures::TearDownPreBrowserWindowDestruction() {
  shields_help_bubble_controller_.reset();
  tab_cycling_controller_.reset();
  screenshot_controller_.reset();
#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat_side_panel_tab_transfer_bridge_.reset();
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN)
  crux_vpn_controller_.reset();
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  email_aliases_controller_.reset();
#endif

  if (sidebar_controller_) {
    sidebar_controller_->TearDownPreBrowserWindowDestruction();
#if BUILDFLAG(ENABLE_PLAYLIST)
    playlist_side_panel_coordinator_.reset();
#endif
  }
}

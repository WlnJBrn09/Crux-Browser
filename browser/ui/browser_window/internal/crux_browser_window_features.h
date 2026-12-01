/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_BROWSER_WINDOW_INTERNAL_CRUX_BROWSER_WINDOW_FEATURES_H_
#define CRUX_BROWSER_UI_BROWSER_WINDOW_INTERNAL_CRUX_BROWSER_WINDOW_FEATURES_H_

#include <memory>

#include "base/memory/raw_ref.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "ui/base/unowned_user_data/user_data_factory.h"

class AIChatSidePanelTabTransferBridge;
class BeforeUnloadIgnoreController;
class CruxNonClientHitTestHelper;
class CruxShieldsUIContentsCache;
class CruxVPNController;
class BrowserWindowInterface;
class ClosingLastTabController;
class PlaylistSidePanelCoordinator;
class ShieldsHelpBubbleController;
class TabCyclingController;
class TreeTabSessionManager;
class WindowClosingConfirmController;
class WorkspacesBubbleController;

namespace crux_rewards {
class RewardsPanelCoordinator;
}  // namespace crux_rewards

namespace email_aliases {
class EmailAliasesController;
}  // namespace email_aliases

namespace screenshot {
class ScreenshotController;
}  // namespace screenshot

namespace sidebar {
class SidebarController;
}  // namespace sidebar

// An extension of BrowserWindowFeatures that includes all the features that
// are specific to Crux's browser window.
class CruxBrowserWindowFeatures {
 public:
  explicit CruxBrowserWindowFeatures(BrowserWindowInterface& browser);
  CruxBrowserWindowFeatures(const CruxBrowserWindowFeatures&) = delete;
  CruxBrowserWindowFeatures& operator=(const CruxBrowserWindowFeatures&) =
      delete;
  ~CruxBrowserWindowFeatures();

  void Init();
  void InitPostWindowConstruction();
  void TearDownPreBrowserWindowDestruction();

 private:
  // Features are created through BrowserWindowFeatures' factory so tests can
  // override them.
  static ui::UserDataFactoryWithOwner<BrowserWindowInterface>&
  GetUserDataFactory();

  const raw_ref<BrowserWindowInterface> browser_;

  std::unique_ptr<sidebar::SidebarController> sidebar_controller_;

#if BUILDFLAG(ENABLE_CRUX_VPN)
  std::unique_ptr<CruxVPNController> crux_vpn_controller_;
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  std::unique_ptr<crux_rewards::RewardsPanelCoordinator>
      rewards_panel_coordinator_;
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
  std::unique_ptr<PlaylistSidePanelCoordinator>
      playlist_side_panel_coordinator_;
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
  std::unique_ptr<AIChatSidePanelTabTransferBridge>
      ai_chat_side_panel_tab_transfer_bridge_;
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  std::unique_ptr<email_aliases::EmailAliasesController>
      email_aliases_controller_;
#endif

  std::unique_ptr<CruxShieldsUIContentsCache> crux_shields_ui_contents_cache_;

  std::unique_ptr<CruxNonClientHitTestHelper>
      crux_non_client_hit_test_helper_;

  std::unique_ptr<TreeTabSessionManager> tree_tab_session_manager_;

  std::unique_ptr<TabCyclingController> tab_cycling_controller_;

  std::unique_ptr<ShieldsHelpBubbleController> shields_help_bubble_controller_;

  std::unique_ptr<screenshot::ScreenshotController> screenshot_controller_;

  std::unique_ptr<WorkspacesBubbleController> workspaces_bubble_controller_;

  std::unique_ptr<WindowClosingConfirmController>
      window_closing_confirm_controller_;

  std::unique_ptr<ClosingLastTabController> closing_last_tab_controller_;

  std::unique_ptr<BeforeUnloadIgnoreController>
      before_unload_ignore_controller_;
};

#endif  // CRUX_BROWSER_UI_BROWSER_WINDOW_INTERNAL_CRUX_BROWSER_WINDOW_FEATURES_H_

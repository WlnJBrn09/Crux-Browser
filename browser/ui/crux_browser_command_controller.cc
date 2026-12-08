/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_browser_command_controller.h"

#include <optional>

#include "base/check.h"
#include "base/check_is_test.h"
#include "base/containers/fixed_flat_set.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/logging.h"
#include "base/metrics/user_metrics.h"
#include "base/notreached.h"
#include "base/task/sequenced_task_runner.h"
#include "base/types/to_address.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/send_tab_to_self/send_tab_to_self_util.h"
#include "chrome/browser/ui/actions/chrome_action_id.h"
#include "chrome/browser/ui/browser_actions.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_tabstrip.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/tabs/tab_change_type.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/tabs/tab_strip_model_observer.h"
#include "chrome/browser/ui/tabs/tab_strip_user_gesture_details.h"
#include "chrome/browser/ui/toasts/api/toast_id.h"
#include "chrome/browser/ui/toasts/toast_controller.h"
#include "chrome/browser/ui/ui_features.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/sync/base/command_line_switches.h"
#include "content/public/browser/render_view_host.h"
#include "content/public/browser/web_contents.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/profiles/profile_util.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/browser/ui/crux_pages.h"
#include "crux/browser/ui/focus_mode/focus_mode_utils.h"
#include "crux/browser/ui/sidebar/sidebar_utils.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/tabs/crux_tab_strip_model.h"
#include "crux/browser/ui/views/frame/crux_browser_view.h"
#include "crux/browser/ui/views/tabs/crux_tab_layout_menu.h"
#include "crux/browser/ui/views/autofill/personal_details_dialog.h"
#include "crux/browser/ui/views/toolbar/crux_toolbar_view.h"
#include "crux/browser/ui/views/toolbar/screenshot_button.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/commander/common/buildflags/buildflags.h"
#include "crux/components/commands/common/features.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "ui/actions/actions.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/ai_chat/ai_chat_utils.h"
#include "crux/components/ai_chat/core/browser/utils.h"
#include "crux/components/ai_chat/core/common/features.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/browser/crux_vpn/vpn_utils.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/playlist/playlist_service_factory.h"
#include "crux/components/playlist/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
#include "crux/browser/ui/commander/commander_service.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/features.h"
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_rewards/core/rewards_util.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/email_aliases/email_aliases_service_factory.h"
#include "crux/browser/ui/email_aliases/email_aliases_controller.h"
#include "crux/components/email_aliases/features.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/browser/containers/containers_service_factory.h"
#include "crux/components/containers/core/browser/containers_service.h"
#include "crux/components/containers/core/mojom/containers.mojom.h"
#endif

namespace {

bool IsCruxCommands(int id) {
  return id >= IDC_CRUX_COMMANDS_START && id <= IDC_CRUX_COMMANDS_LAST;
}

bool IsCruxOverrideCommands(int id, const PrefService& pref_service) {
  if (id == IDC_TOGGLE_VERTICAL_TABS &&
      tabs::IsUpstreamVerticalTabsForceEnabled()) {
    // The upstream vertical tab strip is active, so the toggle must go through
    // the upstream command controller (which drives the upstream
    // VerticalTabStripStateController). crux::ToggleVerticalTabStrip() would
    // toggle Crux's own pref, which has no effect on the upstream strip.
    return false;
  }
  if (id == IDC_CYCLE_TO_NEXT_TAB || id == IDC_CYCLE_TO_PREV_TAB) {
    // Crux cycles through the whole MRU list while Ctrl is held, whereas
    // upstream's CycleToMruTab() toggles between two tabs. When the pref is
    // off, let upstream handle it so Ctrl-Tab falls back to adjacent-tab
    // navigation.
    return pref_service.GetBoolean(prefs::kCtrlTabMru);
  }
  static constexpr auto kOverrideCommands = base::MakeFixedFlatSet<int>({
      IDC_NEW_WINDOW,
      IDC_NEW_INCOGNITO_WINDOW,
      IDC_TOGGLE_VERTICAL_TABS,
      IDC_SHARING_HUB_SCREENSHOT,
  });
  return kOverrideCommands.contains(id);
}

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
void InvokeAction(actions::ActionId id, actions::ActionItem* scope) {
  actions::ActionManager::Get().FindAction(id, scope)->InvokeAction();
}
#endif

}  // namespace

namespace chrome {

CruxBrowserCommandController::CruxBrowserCommandController(
    BrowserWindowInterface* bwi)
    : BrowserCommandController(bwi),
      browser_(*bwi),
      crux_command_updater_(nullptr) {
  InitCruxCommandState();
#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (auto* vpn_service = crux_vpn::CruxVpnServiceFactory::GetForProfile(
          browser_->GetProfile())) {
    crux_vpn::CruxVpnServiceObserver::Observe(vpn_service);
  }
#endif
}

CruxBrowserCommandController::~CruxBrowserCommandController() = default;

void CruxBrowserCommandController::OnTabChangedAt(tabs::TabInterface* tab,
                                                   TabChangeType change_type) {
  UpdateCommandEnabled(IDC_CLOSE_DUPLICATE_TABS,
                       crux::HasDuplicatesOfActiveTab(&*browser_));
  UpdateCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS,
                       crux::HasAnyDuplicateTabs(&*browser_));
  UpdateCommandsForTabs();
  UpdateCommandsForSend();
  UpdateCommandForBlockElements();
}

void CruxBrowserCommandController::OnTabPinnedStateChanged(
    tabs::TabInterface* tab,
    int index) {
  BrowserCommandController::OnTabPinnedStateChanged(tab, index);
  UpdateCommandsForPin();
}

void CruxBrowserCommandController::OnTabStripModelChanged(
    TabStripModel* tab_strip_model,
    const TabStripModelChange& change,
    const TabStripSelectionChange& selection) {
  BrowserCommandController::OnTabStripModelChanged(tab_strip_model, change,
                                                   selection);

  UpdateCommandEnabled(IDC_WINDOW_CLOSE_TABS_TO_LEFT,
                       crux::CanCloseTabsToLeft(&*browser_));
  UpdateCommandEnabled(IDC_CLOSE_DUPLICATE_TABS,
                       crux::HasDuplicatesOfActiveTab(&*browser_));
  UpdateCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS,
                       crux::HasAnyDuplicateTabs(&*browser_));
  UpdateCommandsForTabs();
  UpdateCommandsForSend();
  UpdateCommandsForPin();
  UpdateCommandForBlockElements();

  if (browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL &&
      selection.active_tab_changed()) {
    UpdateCommandForSplitView();
  }
}

void CruxBrowserCommandController::OnSplitTabChanged(
    const SplitTabChange& change) {
  UpdateCommandForSplitView();
}

void CruxBrowserCommandController::OnTabGroupChanged(
    const TabGroupChange& change) {
  UpdateCommandsForTabs();
}

bool CruxBrowserCommandController::SupportsCommand(int id) const {
  return IsCruxCommands(id) ? crux_command_updater_.SupportsCommand(id)
                             : BrowserCommandController::SupportsCommand(id);
}

bool CruxBrowserCommandController::IsCommandEnabled(int id) const {
  if (id == IDC_COMMANDER) {
    // When the display mode of the toolbar isn't normal, the omnibox is set to
    // readonly. This is checked here as the browser view isn't not fully
    // initialized in InitCruxCommandState().
    auto* browser_view =
        CruxBrowserView::GetBrowserViewForBrowser(base::to_address(browser_));
    if (!browser_view) {
      // Can be null in tests.
      return false;
    }
    return crux_command_updater_.IsCommandEnabled(id) &&
           browser_view->toolbar()->display_mode() ==
               ToolbarView::DisplayMode::kNormal;
  }

  return IsCruxCommands(id) ? crux_command_updater_.IsCommandEnabled(id)
                             : BrowserCommandController::IsCommandEnabled(id);
}

bool CruxBrowserCommandController::ExecuteCommandWithDispositionAndContext(
    int id,
    ui::mojom::WindowOpenDisposition disposition,
    std::optional<actions::ActionInvocationContext> context,
    base::TimeTicks time_stamp) {
  // IDC_NEW_SPLIT_TAB splits the active tab, and the web panel's tab must never
  // join a split. Refuse here rather than disabling the command: its enabled
  // state is owned by upstream, which re-enables it from tab strip
  // notifications Crux doesn't all observe, so the disable would go stale.
  if (id == IDC_NEW_SPLIT_TAB &&
      sidebar::IsWebPanelTabActive(base::to_address(browser_))) {
    return true;
  }

  return IsCruxCommands(id) || IsCruxOverrideCommands(
                                    id, *browser_->GetProfile()->GetPrefs())
             ? ExecuteCruxCommandWithDisposition(id, disposition, time_stamp)
             : BrowserCommandController::
                   ExecuteCommandWithDispositionAndContext(
                       id, disposition, std::move(context), time_stamp);
}

void CruxBrowserCommandController::AddCommandObserver(
    int id,
    CommandObserver* observer) {
  IsCruxCommands(id)
      ? crux_command_updater_.AddCommandObserver(id, observer)
      : BrowserCommandController::AddCommandObserver(id, observer);
}

void CruxBrowserCommandController::RemoveCommandObserver(
    int id,
    CommandObserver* observer) {
  IsCruxCommands(id)
      ? crux_command_updater_.RemoveCommandObserver(id, observer)
      : BrowserCommandController::RemoveCommandObserver(id, observer);
}

void CruxBrowserCommandController::RemoveCommandObserver(
    CommandObserver* observer) {
  crux_command_updater_.RemoveCommandObserver(observer);
  BrowserCommandController::RemoveCommandObserver(observer);
}

bool CruxBrowserCommandController::UpdateCommandEnabled(int id, bool state) {
  return IsCruxCommands(id)
             ? crux_command_updater_.UpdateCommandEnabled(id, state)
             : BrowserCommandController::UpdateCommandEnabled(id, state);
}

void CruxBrowserCommandController::InitCruxCommandState() {
  // Sync, Rewards, and Wallet pages don't work in tor(guest) sessions.
  // They also don't work in private windows but they are redirected
  // to a normal window in this case.
  const bool is_guest_session = browser_->GetProfile()->IsGuestSession();
  if (!is_guest_session) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    UpdateCommandForCruxRewards();
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    UpdateCommandForCruxWallet();
#endif
    if (syncer::IsSyncAllowedByFlag()) {
      UpdateCommandForCruxSync();
    }
  }
  UpdateCommandForWebcompatReporter();
#if BUILDFLAG(ENABLE_TOR)
  UpdateCommandForTor();
#endif
  UpdateCommandForSidebar();
  UpdateCommandForCruxVPN();
  UpdateCommandForPlaylist();
  UpdateCommandForWaybackMachine();
  pref_change_registrar_.Init(browser_->GetProfile()->GetPrefs());

  if (!is_guest_session) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    pref_change_registrar_.Add(
        crux_rewards::prefs::kDisabledByPolicy,
        base::BindRepeating(
            &CruxBrowserCommandController::UpdateCommandForCruxRewards,
            base::Unretained(this)));
#endif
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    pref_change_registrar_.Add(
        crux_wallet::kCruxWalletDisabledByPolicy,
        base::BindRepeating(
            &CruxBrowserCommandController::UpdateCommandForCruxWallet,
            base::Unretained(this)));
#endif
  }

#if BUILDFLAG(ENABLE_AI_CHAT)
  UpdateCommandForAIChat();
  if (ai_chat::IsAllowedForContext(browser_->GetProfile(), false)) {
    pref_change_registrar_.Add(
        ai_chat::prefs::kEnabledByPolicy,
        base::BindRepeating(
            &CruxBrowserCommandController::UpdateCommandForAIChat,
            base::Unretained(this)));
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (crux_vpn::IsAllowedForContext(browser_->GetProfile())) {
    pref_change_registrar_.Add(
        crux_vpn::prefs::kManagedCruxVPNDisabled,
        base::BindRepeating(
            &CruxBrowserCommandController::UpdateCommandForCruxVPN,
            base::Unretained(this)));
  }
#endif
  bool add_new_profile_enabled = !is_guest_session;
  bool open_guest_profile_enabled = !is_guest_session;
  if (!is_guest_session) {
    if (PrefService* local_state = g_browser_process->local_state()) {
      add_new_profile_enabled =
          local_state->GetBoolean(prefs::kBrowserAddPersonEnabled);
      open_guest_profile_enabled =
          local_state->GetBoolean(prefs::kBrowserGuestModeEnabled);
    }
  }
  UpdateCommandEnabled(IDC_ADD_NEW_PROFILE, add_new_profile_enabled);
  UpdateCommandEnabled(IDC_OPEN_GUEST_PROFILE, open_guest_profile_enabled);
  UpdateCommandEnabled(IDC_COPY_CLEAN_LINK, true);
  UpdateCommandEnabled(IDC_TOGGLE_TAB_MUTE, true);

#if BUILDFLAG(ENABLE_SPEEDREADER)
  if (base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature)) {
    UpdateCommandEnabled(IDC_SPEEDREADER_ICON_ONCLICK, true);
  }
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
  UpdateCommandEnabled(IDC_COMMANDER, commander::IsEnabled());
#endif

  UpdateCommandEnabled(IDC_SHOW_APPS_PAGE,
                       !browser_->GetProfile()->IsPrimaryOTRProfile());

  UpdateCommandEnabled(IDC_TOGGLE_VERTICAL_TABS, true);
  UpdateCommandEnabled(IDC_TOGGLE_VERTICAL_TABS_WINDOW_TITLE, true);
  UpdateCommandEnabled(IDC_TOGGLE_VERTICAL_TABS_EXPANDED, true);
  UpdateCommandEnabled(IDC_SHOW_CRUX_MOUSE_SETTINGS, true);
  UpdateCommandEnabled(IDC_EDIT_PERSONAL_DETAILS,
                       !browser_->GetProfile()->IsOffTheRecord());
  UpdateCommandEnabled(IDC_FILL_PERSONAL_DETAILS,
                       !browser_->GetProfile()->IsOffTheRecord());
  UpdateCommandEnabled(
      IDC_SHOW_TAB_LAYOUT_MENU,
      browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL);

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  UpdateCommandEnabled(IDC_CONFIGURE_CRUX_NEWS,
                       !browser_->GetProfile()->IsOffTheRecord() &&
                           !browser_->GetProfile()->GetPrefs()->GetBoolean(
                               crux_news::prefs::kCruxNewsDisabledByPolicy));
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

  UpdateCommandEnabled(
      IDC_CONFIGURE_SHORTCUTS,
      base::FeatureList::IsEnabled(commands::features::kCruxCommands));

#if BUILDFLAG(ENABLE_CRUX_TALK)
  UpdateCommandEnabled(IDC_SHOW_CRUX_TALK,
                       !browser_->GetProfile()->GetPrefs()->GetBoolean(
                           crux_talk::prefs::kDisabledByPolicy));
#endif
  // Shields settings are fixed in Crux: nothing toggles them per site.
  UpdateCommandEnabled(IDC_TOGGLE_SHIELDS, false);
  UpdateCommandEnabled(IDC_TOGGLE_JAVASCRIPT, false);
  UpdateCommandForBlockElements();

  UpdateCommandEnabled(IDC_CLOSE_DUPLICATE_TABS,
                       crux::HasDuplicatesOfActiveTab(&*browser_));
  UpdateCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS,
                       crux::HasAnyDuplicateTabs(&*browser_));
  UpdateCommandEnabled(IDC_WINDOW_ADD_ALL_TABS_TO_NEW_GROUP, true);

  UpdateCommandEnabled(IDC_SCROLL_TAB_TO_TOP, true);
  UpdateCommandEnabled(IDC_SCROLL_TAB_TO_BOTTOM, true);

  UpdateCommandEnabled(IDC_CRUX_SEND_TAB_TO_SELF, true);

  UpdateCommandsForTabs();
  UpdateCommandsForSend();
  UpdateCommandsForPin();

  UpdateCommandEnabled(IDC_TOGGLE_ALL_BOOKMARKS_BUTTON_VISIBILITY, true);
  UpdateCommandEnabled(IDC_EXPORT_ALL_BOOKMARKS, true);

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  UpdateCommandEnabled(
      IDC_SHOW_EMAIL_ALIASES,
      email_aliases::features::IsEmailAliasesEnabled() &&
          email_aliases::EmailAliasesServiceFactory::GetServiceForProfile(
              browser_->GetProfile()));
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
  auto* containers_service =
      ContainersServiceFactory::GetForProfile(browser_->GetProfile());

  const bool enable_containers_commands =
      containers_service && containers_service->ShouldShowContainerControls();

  UpdateCommandEnabled(IDC_NEW_TEMPORARY_CONTAINER, enable_containers_commands);

  const size_t container_count =
      enable_containers_commands ? containers_service->GetContainers().size()
                                 : 0;

  for (int id = IDC_NEW_TAB_IN_CONTAINER_1; id <= IDC_NEW_TAB_IN_CONTAINER_9;
       ++id) {
    const int index = id - IDC_NEW_TAB_IN_CONTAINER_1;
    UpdateCommandEnabled(id, index < static_cast<int>(container_count));
  }
#endif

  if (browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL) {
    // Delete these when upstream enables by default.
    UpdateCommandEnabled(IDC_READING_LIST_MENU_ADD_TAB, true);
    UpdateCommandEnabled(IDC_READING_LIST_MENU_SHOW_UI, true);
  }

  UpdateCommandEnabled(IDC_FORCE_PASTE, true);

  UpdateCommandForFocusMode();
}

void CruxBrowserCommandController::UpdateCommandsForFullscreenMode() {
  BrowserCommandController::UpdateCommandsForFullscreenMode();

#if BUILDFLAG(IS_MAC)
  // A vertical tab toggle requested while fullscreen is applied once the
  // window leaves fullscreen. Post it so that the tab strip switch doesn't
  // run in the middle of the fullscreen state change notifications.
  if (pending_vertical_tabs_enabled_ && window() && !window()->IsFullscreen()) {
    base::SequencedTaskRunner::GetCurrentDefault()->PostTask(
        FROM_HERE,
        base::BindOnce(
            &CruxBrowserCommandController::ApplyPendingVerticalTabsToggle,
            weak_factory_.GetWeakPtr()));
  }
#endif
}

#if BUILDFLAG(IS_MAC)
void CruxBrowserCommandController::ToggleVerticalTabsWhileFullscreen() {
  // On macOS, vertical tabs can't be switched while the window is fullscreen:
  // immersive fullscreen (enabled by default) isn't compatible with switching
  // the tab strip mode in place, and the switch crashes. See the comments in
  // WindowFeatureController::UsesImmersiveFullscreenMode() for more detail.
  // Like upstream Chrome does for its own vertical tabs, remember the request,
  // apply it when the window leaves fullscreen, and tell the user so with a
  // toast that also offers to exit fullscreen.
  // Nothing shows the pending switch once the toast is gone (the tab strip and
  // the settings toggle keep showing the current mode), so toggling again
  // repeats the request instead of cancelling it.
  const bool target =
      !browser_->GetProfile()->GetOriginalProfile()->GetPrefs()->GetBoolean(
          crux_tabs::kVerticalTabsEnabled);
  pending_vertical_tabs_enabled_ = target;
  if (auto* toast_controller = ToastController::From(&*browser_)) {
    toast_controller->MaybeShowToast(
        ToastParams(target ? ToastId::kTabStripSwitchDelayedVertical
                           : ToastId::kTabStripSwitchDelayedHorizontal));
  }
}

void CruxBrowserCommandController::ApplyPendingVerticalTabsToggle() {
  if (!pending_vertical_tabs_enabled_ || !window() ||
      window()->IsFullscreen()) {
    return;
  }

  const bool target = *pending_vertical_tabs_enabled_;
  pending_vertical_tabs_enabled_.reset();
  if (browser_->GetProfile()->GetOriginalProfile()->GetPrefs()->GetBoolean(
          crux_tabs::kVerticalTabsEnabled) != target) {
    ToggleVerticalTabStrip();
  }
}
#endif  // BUILDFLAG(IS_MAC)

void CruxBrowserCommandController::ToggleVerticalTabStrip() {
  crux::ToggleVerticalTabStrip(&*browser_);
  if (auto* browser_view =
          CruxBrowserView::GetBrowserViewForBrowser(&*browser_)) {
    browser_view->InvalidateLayout();
  }
}

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
void CruxBrowserCommandController::UpdateCommandForCruxRewards() {
  UpdateCommandEnabled(
      IDC_SHOW_CRUX_REWARDS,
      crux_rewards::IsSupported(browser_->GetProfile()->GetPrefs()));
}
#endif

void CruxBrowserCommandController::UpdateCommandForWebcompatReporter() {
  UpdateCommandEnabled(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER, true);
}

#if BUILDFLAG(ENABLE_TOR)
void CruxBrowserCommandController::UpdateCommandForTor() {
  // Enable new tor connection only for tor profile.
  UpdateCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE,
                       browser_->GetProfile()->IsTor());
  UpdateCommandEnabled(
      IDC_NEW_OFFTHERECORD_WINDOW_TOR,
      !TorProfileServiceFactory::IsTorDisabled(browser_->GetProfile()));
}
#endif

void CruxBrowserCommandController::UpdateCommandForSidebar() {
  if (sidebar::CanUseSidebar(&*browser_)) {
    UpdateCommandEnabled(IDC_SIDEBAR_SHOW_OPTION_MENU, true);
    UpdateCommandEnabled(IDC_SIDEBAR_TOGGLE_POSITION, true);
    UpdateCommandEnabled(IDC_TOGGLE_SIDEBAR, true);
    UpdateCommandEnabled(IDC_TOGGLE_BOOKMARKS_SIDE_PANEL, true);
    UpdateCommandEnabled(IDC_TOGGLE_READING_LIST_SIDE_PANEL, true);
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
    UpdateCommandEnabled(
        IDC_TOGGLE_PLAYLIST_SIDE_PANEL,
        playlist::IsPlaylistAllowed(browser_->GetProfile()->GetPrefs()));
#endif
#if BUILDFLAG(ENABLE_CRUX_NEWS)
    // The Crux News side panel is only shown when the sidebar feature is on
    // and the user has opted into Crux News.
    UpdateCommandEnabled(
        IDC_TOGGLE_CRUX_NEWS_SIDE_PANEL,
        base::FeatureList::IsEnabled(crux_news::features::kCruxNewsSidebar) &&
            crux_news::IsEnabled(browser_->GetProfile()->GetPrefs()));
#endif
  }
}

#if BUILDFLAG(ENABLE_AI_CHAT)
void CruxBrowserCommandController::UpdateCommandForAIChat() {
  // AI Chat command implementation needs sidebar
  bool allowed_for_context =
      ai_chat::IsAllowedForContext(browser_->GetProfile());
  UpdateCommandEnabled(IDC_TOGGLE_AI_CHAT, sidebar::CanUseSidebar(&*browser_) &&
                                               allowed_for_context);
  UpdateCommandEnabled(
      IDC_OPEN_FULL_PAGE_CHAT,
      ai_chat::features::IsAIChatHistoryEnabled() && allowed_for_context);
}
#endif

void CruxBrowserCommandController::UpdateCommandForCruxVPN() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (!crux_vpn::IsCruxVPNEnabled(browser_->GetProfile())) {
    UpdateCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL, false);
    UpdateCommandEnabled(IDC_CRUX_VPN_MENU, false);
    UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON, false);
    UpdateCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK, false);
    UpdateCommandEnabled(IDC_ABOUT_CRUX_VPN, false);
    UpdateCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN, false);
    UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN, false);
#if BUILDFLAG(IS_WIN)
    UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN_TRAY_ICON, false);
#endif
    return;
  }
  UpdateCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL, true);
  UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON, true);
#if BUILDFLAG(IS_WIN)
  UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN_TRAY_ICON, true);
#endif
  UpdateCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK, true);
  UpdateCommandEnabled(IDC_ABOUT_CRUX_VPN, true);
  UpdateCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN, true);

  if (auto* vpn_service = crux_vpn::CruxVpnServiceFactory::GetForProfile(
          browser_->GetProfile())) {
    // Only show vpn sub menu for purchased user.
    UpdateCommandEnabled(IDC_CRUX_VPN_MENU, vpn_service->IsPurchased());
    UpdateCommandEnabled(IDC_TOGGLE_CRUX_VPN, vpn_service->IsPurchased());
  }
#endif
}

void CruxBrowserCommandController::UpdateCommandForPlaylist() {
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (playlist::IsPlaylistAllowed(browser_->GetProfile()->GetPrefs())) {
    UpdateCommandEnabled(
        IDC_SHOW_PLAYLIST_BUBBLE,
        browser_->GetType() == BrowserWindowInterface::Type::TYPE_NORMAL &&
            playlist::PlaylistServiceFactory::GetForBrowserContext(
                browser_->GetProfile()));
  }
#endif
}

void CruxBrowserCommandController::UpdateCommandForWaybackMachine() {
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  UpdateCommandEnabled(IDC_SHOW_WAYBACK_MACHINE_BUBBLE, true);
#endif
}

void CruxBrowserCommandController::UpdateCommandsForTabs() {
  UpdateCommandEnabled(IDC_WINDOW_MUTE_ALL_TABS,
                       crux::CanMuteAllTabs(&*browser_, false));
  UpdateCommandEnabled(IDC_WINDOW_MUTE_OTHER_TABS,
                       crux::CanMuteAllTabs(&*browser_, true));
  UpdateCommandEnabled(IDC_WINDOW_UNMUTE_ALL_TABS,
                       crux::CanUnmuteAllTabs(&*browser_));

  UpdateCommandEnabled(IDC_GROUP_TABS_ON_CURRENT_ORIGIN, true);
  UpdateCommandEnabled(IDC_MOVE_GROUP_TO_NEW_WINDOW, true);

  bool is_in_group = crux::IsInGroup(&*browser_);
  bool has_ungrouped_tabs = crux::HasUngroupedTabs(&*browser_);
  UpdateCommandEnabled(IDC_WINDOW_GROUP_UNGROUPED_TABS, has_ungrouped_tabs);
  UpdateCommandEnabled(IDC_WINDOW_UNGROUP_GROUP, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_REMOVE_TAB_FROM_GROUP, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_NAME_GROUP, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_NEW_TAB_IN_GROUP, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_UNGROUP_ALL_TABS,
                       crux::CanUngroupAllTabs(&*browser_));
  UpdateCommandEnabled(IDC_WINDOW_TOGGLE_GROUP_EXPANDED, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_CLOSE_UNGROUPED_TABS, has_ungrouped_tabs);
  UpdateCommandEnabled(IDC_WINDOW_CLOSE_TABS_NOT_IN_CURRENT_GROUP, is_in_group);
  UpdateCommandEnabled(IDC_WINDOW_CLOSE_GROUP, is_in_group);

  UpdateCommandEnabled(IDC_WINDOW_BRING_ALL_TABS,
                       crux::CanBringAllTabs(&*browser_));
}

void CruxBrowserCommandController::UpdateCommandsForSend() {
  UpdateCommandEnabled(
      IDC_CRUX_SEND_TAB_TO_SELF,
      send_tab_to_self::ShouldDisplayEntryPoint(
          browser_->tab_strip_model()->GetActiveWebContents()));
}

void CruxBrowserCommandController::UpdateCommandsForPin() {
  UpdateCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS,
                       crux::CanCloseUnpinnedTabs(&*browser_));
}

void CruxBrowserCommandController::UpdateCommandForBlockElements() {
  auto* contents = browser_->tab_strip_model()->GetActiveWebContents();
  const bool enabled =
      base::FeatureList::IsEnabled(
          crux_shields::features::kCruxShieldsElementPicker) &&
      contents && contents->GetLastCommittedURL().SchemeIsHTTPOrHTTPS();
  UpdateCommandEnabled(IDC_BLOCK_ELEMENTS, enabled);
}

void CruxBrowserCommandController::UpdateCommandForFocusMode() {
  UpdateCommandEnabled(IDC_TOGGLE_FOCUS_MODE,
                       BrowserSupportsFocusMode(base::to_address(browser_)));
}

void CruxBrowserCommandController::UpdateCommandForSplitView() {
  UpdateCommandEnabled(
      IDC_NEW_SPLIT_VIEW,
      crux::CanOpenNewSplitTabsWithSideBySide(base::to_address(browser_)));
  UpdateCommandEnabled(IDC_TILE_TABS, crux::CanSplitTabsWithSideBySide(
                                          base::to_address(browser_)));

  const bool is_split_tabs = crux::IsSplitTabs(base::to_address(browser_));
  for (auto command_enabled_when_tab_is_split :
       {IDC_BREAK_TILE, IDC_SWAP_SPLIT_VIEW}) {
    UpdateCommandEnabled(command_enabled_when_tab_is_split, is_split_tabs);
  }
}

void CruxBrowserCommandController::UpdateCommandForCruxSync() {
  UpdateCommandEnabled(IDC_SHOW_CRUX_SYNC, true);
}

#if BUILDFLAG(ENABLE_CRUX_WALLET)
void CruxBrowserCommandController::UpdateCommandForCruxWallet() {
  const bool allowed =
      crux_wallet::IsAllowed(browser_->GetProfile()->GetPrefs());
  UpdateCommandEnabled(IDC_SHOW_CRUX_WALLET, allowed);
  UpdateCommandEnabled(IDC_SHOW_CRUX_WALLET_PANEL, allowed);
  UpdateCommandEnabled(IDC_CLOSE_CRUX_WALLET_PANEL, allowed);
}
#endif

bool CruxBrowserCommandController::ExecuteCruxCommandWithDisposition(
    int id,
    ui::mojom::WindowOpenDisposition disposition,
    base::TimeTicks time_stamp) {
  if (!SupportsCommand(id) || !IsCommandEnabled(id)) {
    return false;
  }

  if (browser_->tab_strip_model()->active_index() == TabStripModel::kNoTab) {
    return true;
  }

  DCHECK(IsCommandEnabled(id)) << "Invalid/disabled command " << id;

  switch (id) {
    case IDC_NEW_WINDOW:
      // Use chromium's action for non-Tor profiles.
      if (!browser_->GetProfile()->IsTor()) {
        return BrowserCommandController::
            ExecuteCommandWithDispositionAndContext(id, disposition,
                                                    std::nullopt, time_stamp);
      }
      NewEmptyWindow(browser_->GetProfile()->GetOriginalProfile());
      break;
    case IDC_NEW_INCOGNITO_WINDOW:
      // Use chromium's action for non-Tor profiles.
      if (!browser_->GetProfile()->IsTor()) {
        return BrowserCommandController::
            ExecuteCommandWithDispositionAndContext(id, disposition,
                                                    std::nullopt, time_stamp);
      }
      NewIncognitoWindow(browser_->GetProfile()->GetOriginalProfile());
      break;
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
    case IDC_SHOW_CRUX_REWARDS:
      crux::ShowCruxRewards(&*browser_);
      break;
#endif
    case IDC_SHOW_CRUX_WEBCOMPAT_REPORTER:
      crux::ShowWebcompatReporter(&*browser_);
      break;
#if BUILDFLAG(ENABLE_TOR)
    case IDC_NEW_OFFTHERECORD_WINDOW_TOR:
      crux::NewOffTheRecordWindowTor(&*browser_);
      break;
    case IDC_NEW_TOR_CONNECTION_FOR_SITE:
      crux::NewTorConnectionForSite(&*browser_);
      break;
#endif
    case IDC_SHOW_CRUX_SYNC:
      crux::ShowSync(&*browser_);
      break;
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case IDC_SHOW_CRUX_WALLET:
      crux::ShowCruxWallet(&*browser_);
      break;
#endif
#if BUILDFLAG(ENABLE_AI_CHAT)
    case IDC_TOGGLE_AI_CHAT:
      crux::ToggleAIChat(&*browser_);
      break;
    case IDC_OPEN_FULL_PAGE_CHAT:
      crux::ShowFullpageChat(&*browser_);
      break;
#endif
    case IDC_SPEEDREADER_ICON_ONCLICK:
      crux::MaybeDistillAndShowSpeedreaderBubble(&*browser_);
      break;
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case IDC_SHOW_CRUX_WALLET_PANEL:
      crux::ShowWalletBubble(&*browser_);
      break;
    case IDC_CLOSE_CRUX_WALLET_PANEL:
      crux::CloseWalletBubble(&*browser_);
      break;
#endif
    case IDC_SHOW_CRUX_VPN_PANEL:
      crux::ShowCruxVPNBubble(&*browser_);
      break;
    case IDC_TOGGLE_CRUX_VPN_TRAY_ICON:
      crux::ToggleCruxVPNTrayIcon();
      break;
    case IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON:
      crux::ToggleCruxVPNButton(&*browser_);
      break;
    case IDC_SEND_CRUX_VPN_FEEDBACK:
    case IDC_ABOUT_CRUX_VPN:
    case IDC_MANAGE_CRUX_VPN_PLAN:
      crux::OpenCruxVPNUrls(&*browser_, id);
      break;
    case IDC_SIDEBAR_TOGGLE_POSITION:
      crux::ToggleSidebarPosition(&*browser_);
      break;
    case IDC_TOGGLE_SIDEBAR:
      crux::ToggleSidebar(&*browser_);
      break;
    case IDC_TOGGLE_BOOKMARKS_SIDE_PANEL:
      crux::ToggleSidePanel(&*browser_, SidePanelEntryId::kBookmarks);
      break;
    case IDC_TOGGLE_READING_LIST_SIDE_PANEL:
      crux::ToggleSidePanel(&*browser_, SidePanelEntryId::kReadingList);
      break;
    case IDC_TOGGLE_PLAYLIST_SIDE_PANEL:
      crux::ToggleSidePanel(&*browser_, SidePanelEntryId::kPlaylist);
      break;
    case IDC_TOGGLE_CRUX_NEWS_SIDE_PANEL:
      crux::ToggleSidePanel(&*browser_, SidePanelEntryId::kCruxNews);
      break;
    case IDC_COPY_CLEAN_LINK:
      crux::CopySanitizedURL(
          &*browser_,
          browser_->tab_strip_model()->GetActiveWebContents()->GetVisibleURL());
      break;
    case IDC_TOGGLE_TAB_MUTE:
      crux::ToggleActiveTabAudioMute(&*browser_);
      break;
    case IDC_TOGGLE_VERTICAL_TABS:
      CHECK(!tabs::IsUpstreamVerticalTabsForceEnabled());
#if BUILDFLAG(IS_MAC)
      if (window() && window()->IsFullscreen()) {
        ToggleVerticalTabsWhileFullscreen();
        break;
      }
#endif
      ToggleVerticalTabStrip();
      break;
    case IDC_SHARING_HUB_SCREENSHOT: {
      auto* browser_view =
          CruxBrowserView::GetBrowserViewForBrowser(&*browser_);
      auto* toolbar =
          views::AsViewClass<CruxToolbarView>(browser_view->toolbar());
      if (auto* screenshot_button = toolbar->screenshot_button()) {
        screenshot_button->ShowBubbleAndRevealButtonTemporarily();
      } else {
        chrome::ScreenshotCapture(&*browser_);
      }
      break;
    }
    case IDC_TOGGLE_VERTICAL_TABS_WINDOW_TITLE:
      crux::ToggleWindowTitleVisibilityForVerticalTabs(&*browser_);
      break;
    case IDC_TOGGLE_VERTICAL_TABS_EXPANDED:
      crux::ToggleVerticalTabStripExpanded(&*browser_);
      break;
#if BUILDFLAG(ENABLE_CRUX_NEWS)
    case IDC_CONFIGURE_CRUX_NEWS:
      crux::ShowCruxNewsConfigure(&*browser_);
      break;
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
    case IDC_CONFIGURE_SHORTCUTS:
      crux::ShowShortcutsPage(&*browser_);
      break;
#if BUILDFLAG(ENABLE_CRUX_TALK)
    case IDC_SHOW_CRUX_TALK:
      crux::ShowCruxTalk(&*browser_);
      break;
#endif
    case IDC_TOGGLE_SHIELDS:
      crux::ToggleShieldsEnabled(&*browser_);
      break;
    case IDC_TOGGLE_JAVASCRIPT:
      crux::ToggleJavascriptEnabled(&*browser_);
      break;
    case IDC_BLOCK_ELEMENTS:
      crux::LaunchContentPicker(&*browser_);
      break;
    case IDC_SHOW_PLAYLIST_BUBBLE:
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
      crux::ShowPlaylistBubble(&*browser_);
      break;
#else
      NOTREACHED() << " This command shouldn't be enabled";
#endif
    case IDC_SHOW_WAYBACK_MACHINE_BUBBLE:
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
      InvokeAction(kActionShowWaybackMachine,
                   BrowserActions::From(&*browser_)->root_action_item());
#endif
      break;
    case IDC_GROUP_TABS_ON_CURRENT_ORIGIN:
      crux::GroupTabsOnCurrentOrigin(&*browser_);
      break;
    case IDC_MOVE_GROUP_TO_NEW_WINDOW:
      crux::MoveGroupToNewWindow(&*browser_);
      break;
    case IDC_CLOSE_DUPLICATE_TABS:
      crux::CloseDuplicatesOfActiveTab(&*browser_);
      break;
    case IDC_CLOSE_ALL_DUPLICATE_TABS:
      crux::CloseAllDuplicateTabs(&*browser_);
      break;
    case IDC_WINDOW_CLOSE_TABS_TO_LEFT:
      crux::CloseTabsToLeft(&*browser_);
      break;
    case IDC_WINDOW_CLOSE_UNPINNED_TABS:
      crux::CloseUnpinnedTabs(&*browser_);
      break;
    case IDC_WINDOW_ADD_ALL_TABS_TO_NEW_GROUP:
      crux::AddAllTabsToNewGroup(&*browser_);
      break;
    case IDC_WINDOW_MUTE_ALL_TABS:
      crux::MuteAllTabs(&*browser_, false);
      break;
    case IDC_WINDOW_MUTE_OTHER_TABS:
      crux::MuteAllTabs(&*browser_, true);
      break;
    case IDC_WINDOW_UNMUTE_ALL_TABS:
      crux::UnmuteAllTabs(&*browser_);
      break;
    case IDC_SCROLL_TAB_TO_TOP:
      crux::ScrollTabToTop(&*browser_);
      break;
    case IDC_SCROLL_TAB_TO_BOTTOM:
      crux::ScrollTabToBottom(&*browser_);
      break;
    case IDC_CRUX_SEND_TAB_TO_SELF:
      chrome::SendTabToSelf(&*browser_);
      break;
    case IDC_TOGGLE_ALL_BOOKMARKS_BUTTON_VISIBILITY:
      crux::ToggleAllBookmarksButtonVisibility(base::to_address(browser_));
      break;
    case IDC_EXPORT_ALL_BOOKMARKS:
      crux::ExportAllBookmarks(&*browser_);
      break;
    case IDC_COMMANDER:
#if BUILDFLAG(ENABLE_COMMANDER)
      crux::ToggleCommander(base::to_address(browser_));
#endif
      break;
    case IDC_SHOW_APPS_PAGE:
      crux::ShowAppsPage(&*browser_);
      break;
#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
    case IDC_SHOW_EMAIL_ALIASES:
      email_aliases::EmailAliasesController::From(&*browser_)
          ->OpenSettingsPage(
              email_aliases::SettingsPageMethod::kAppMenu,
              browser_->tab_strip_model()->GetActiveWebContents());
      break;
#endif
#if BUILDFLAG(ENABLE_CONTAINERS)
    case IDC_NEW_TAB_IN_CONTAINER_1:
    case IDC_NEW_TAB_IN_CONTAINER_2:
    case IDC_NEW_TAB_IN_CONTAINER_3:
    case IDC_NEW_TAB_IN_CONTAINER_4:
    case IDC_NEW_TAB_IN_CONTAINER_5:
    case IDC_NEW_TAB_IN_CONTAINER_6:
    case IDC_NEW_TAB_IN_CONTAINER_7:
    case IDC_NEW_TAB_IN_CONTAINER_8:
    case IDC_NEW_TAB_IN_CONTAINER_9: {
      auto* containers_service =
          ContainersServiceFactory::GetForProfile(browser_->GetProfile());

      if (!containers_service ||
          !containers_service->ShouldShowContainerControls()) {
        break;
      }

      const size_t index = static_cast<size_t>(id - IDC_NEW_TAB_IN_CONTAINER_1);
      auto containers = containers_service->GetContainers();

      if (index >= containers.size()) {
        break;
      }

      crux::OpenUrlInContainer(base::to_address(browser_),
                                chrome::GetNewTabURL(&*browser_),
                                containers[index],
                                /*is_link=*/false);

      break;
    }

    case IDC_NEW_TEMPORARY_CONTAINER:
      crux::CreateTemporaryContainerAndOpenUrl(
          base::to_address(browser_), chrome::GetNewTabURL(&*browser_),
          /*is_link=*/false);
      break;
#endif
    case IDC_WINDOW_GROUP_UNGROUPED_TABS:
      crux::GroupUngroupedTabs(&*browser_);
      break;
    case IDC_WINDOW_UNGROUP_GROUP:
      crux::UngroupCurrentGroup(&*browser_);
      break;
    case IDC_WINDOW_REMOVE_TAB_FROM_GROUP:
      crux::RemoveTabFromGroup(&*browser_);
      break;
    case IDC_WINDOW_UNGROUP_ALL_TABS:
      crux::UngroupAllTabs(&*browser_);
      break;
    case IDC_WINDOW_NAME_GROUP:
      crux::NameGroup(&*browser_);
      break;
    case IDC_WINDOW_NEW_TAB_IN_GROUP:
      crux::NewTabInGroup(&*browser_);
      break;
    case IDC_WINDOW_TOGGLE_GROUP_EXPANDED:
      crux::ToggleGroupExpanded(&*browser_);
      break;
    case IDC_WINDOW_CLOSE_UNGROUPED_TABS:
      crux::CloseUngroupedTabs(&*browser_);
      break;
    case IDC_WINDOW_CLOSE_TABS_NOT_IN_CURRENT_GROUP:
      crux::CloseTabsNotInCurrentGroup(&*browser_);
      break;
    case IDC_WINDOW_CLOSE_GROUP:
      crux::CloseGroup(&*browser_);
      break;
    case IDC_WINDOW_BRING_ALL_TABS:
      crux::BringAllTabs(&*browser_);
      break;
    case IDC_NEW_SPLIT_VIEW: {
      chrome::NewSplitTab(base::to_address(browser_),
                          split_tabs::SplitTabLayout::kSideBySide,
                          split_tabs::SplitTabCreatedSource::kToolbarButton);
      break;
    }
    case IDC_TILE_TABS: {
      crux::SplitTabsWithSideBySide(
          base::to_address(browser_),
          split_tabs::SplitTabCreatedSource::kToolbarButton);
      break;
    }
    case IDC_BREAK_TILE: {
      crux::RemoveSplitWithSideBySide(base::to_address(browser_));
      break;
    }
    case IDC_SWAP_SPLIT_VIEW: {
      crux::SwapTabsInSplitWithSideBySide(base::to_address(browser_));
      break;
    }
    case IDC_FORCE_PASTE: {
      crux::ForcePasteInBrowser(base::to_address(browser_));
      break;
    }
    case IDC_TOGGLE_FOCUS_MODE:
      crux::ToggleFocusMode(base::to_address(browser_));
      break;
    case IDC_SHOW_TAB_LAYOUT_MENU:
      crux_tabs::ShowTabLayoutMenu(base::to_address(browser_));
      break;
    case IDC_SHOW_CRUX_MOUSE_SETTINGS:
      chrome::ShowSettingsSubPage(base::to_address(browser_), "cruxMouse");
      break;
    case IDC_EDIT_PERSONAL_DETAILS:
    case IDC_FILL_PERSONAL_DETAILS:
      crux::ShowPersonalDetails(base::to_address(browser_),
                                id == IDC_FILL_PERSONAL_DETAILS);
      break;
    case IDC_CYCLE_TO_NEXT_TAB:
      base::RecordAction(base::UserMetricsAction("Accel_CycleToNextTab"));
      static_cast<CruxTabStripModel*>(browser_->tab_strip_model())
          ->CycleToNextMRUTab(TabStripUserGestureDetails(
              TabStripUserGestureDetails::GestureType::kKeyboard, time_stamp));
      break;
    case IDC_CYCLE_TO_PREV_TAB:
      base::RecordAction(base::UserMetricsAction("Accel_CycleToPrevTab"));
      static_cast<CruxTabStripModel*>(browser_->tab_strip_model())
          ->CycleToPreviousMRUTab(TabStripUserGestureDetails(
              TabStripUserGestureDetails::GestureType::kKeyboard, time_stamp));
      break;
    default:
      LOG(WARNING) << "Received Unimplemented Command: " << id;
      break;
  }

  return true;
}

#if BUILDFLAG(ENABLE_CRUX_VPN)
void CruxBrowserCommandController::OnPurchasedStateChanged(
    crux_vpn::mojom::PurchasedState state,
    const std::optional<std::string>& description) {
  UpdateCommandForCruxVPN();
}
#endif

}  // namespace chrome

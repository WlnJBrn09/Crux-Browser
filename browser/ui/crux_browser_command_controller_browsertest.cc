/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_browser_command_controller.h"

#include <memory>
#include <optional>

#include "base/check.h"
#include "base/functional/callback_helpers.h"
#include "base/run_loop.h"
#include "base/task/sequenced_task_runner.h"
#include "base/test/run_until.h"
#include "base/test/scoped_feature_list.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/browser/ui/focus_mode/focus_mode_controller.h"
#include "crux/browser/ui/focus_mode/focus_mode_features.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/tabs/public/vertical_tab_controller.h"
#include "crux/browser/ui/views/tabs/vertical_tab_utils.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/policy/configuration_policy_handler_list_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_window.h"
#include "chrome/browser/tab_group_sync/tab_group_sync_service_factory.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_tabstrip.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/browser_window/public/create_browser_window.h"
#include "chrome/browser/ui/immersive/immersive_mode_controller.h"
#include "chrome/browser/ui/toasts/api/toast_id.h"
#include "chrome/browser/ui/toasts/toast_controller.h"
#include "chrome/browser/ui/ui_features.h"
#include "chrome/common/webui_url_constants.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "chrome/test/base/web_ui_mocha_browser_test.h"
#include "components/policy/core/browser/browser_policy_connector.h"
#include "components/policy/core/common/mock_configuration_policy_provider.h"
#include "components/policy/core/common/policy_map.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_service.h"
#include "components/saved_tab_groups/public/tab_group_sync_service.h"
#include "components/sync/base/command_line_switches.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/test_utils.h"
#include "net/test/embedded_test_server/embedded_test_server.h"

#if BUILDFLAG(IS_MAC)
#include "ui/base/test/scoped_fake_nswindow_fullscreen.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/rewards_util.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/browser/ui/email_aliases/email_aliases_controller.h"
#include "crux/components/email_aliases/features.h"
#include "crux/components/email_aliases/pref_names.h"
#include "third_party/abseil-cpp/absl/cleanup/cleanup.h"
#endif

#if defined(TOOLKIT_VIEWS)
#include "chrome/browser/ui/side_panel/side_panel_entry.h"
#include "chrome/browser/ui/side_panel/side_panel_entry_id.h"
#include "chrome/browser/ui/side_panel/side_panel_entry_key.h"
#include "chrome/browser/ui/side_panel/side_panel_enums.h"
#include "chrome/browser/ui/side_panel/side_panel_ui.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/side_panel/side_panel.h"
#include "chrome/browser/ui/views/side_panel/side_panel_coordinator.h"
#endif

class CruxBrowserCommandControllerTest : public InProcessBrowserTest {
 public:
  CruxBrowserCommandControllerTest() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
    scoped_feature_list_.InitWithFeatures(
        {skus::features::kSkusFeature, crux_vpn::features::kCruxVPN}, {});
#endif
  }
  void SetUpInProcessBrowserTestFixture() override {
    InProcessBrowserTest::SetUpInProcessBrowserTestFixture();
    provider_.SetDefaultReturns(
        /*is_initialization_complete_return=*/true,
        /*is_first_policy_load_complete_return=*/true);
    policy::BrowserPolicyConnector::SetPolicyProviderForTesting(&provider_);
  }

#if BUILDFLAG(ENABLE_AI_CHAT)
  void BlockAIChatByPolicy(bool value) {
    policy::PolicyMap policies;
    policies.Set(policy::key::kCruxAIChatEnabled,
                 policy::POLICY_LEVEL_MANDATORY, policy::POLICY_SCOPE_MACHINE,
                 policy::POLICY_SOURCE_PLATFORM, base::Value(!value), nullptr);
    provider_.UpdateChromePolicy(policies);
    EXPECT_EQ(ai_chat::IsAIChatEnabled(browser()->GetProfile()->GetPrefs()),
              !value);
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  void BlockRewardsByPolicy(bool value) {
    policy::PolicyMap policies;
    policies.Set(policy::key::kCruxRewardsDisabled,
                 policy::POLICY_LEVEL_MANDATORY, policy::POLICY_SCOPE_USER,
                 policy::POLICY_SOURCE_PLATFORM, base::Value(value), nullptr);
    provider_.UpdateChromePolicy(policies);
    EXPECT_EQ(crux_rewards::IsSupported(browser()->GetProfile()->GetPrefs()),
              !value);
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  void BlockWalletByPolicy(bool value) {
    policy::PolicyMap policies;
    policies.Set(policy::key::kCruxWalletDisabled,
                 policy::POLICY_LEVEL_MANDATORY, policy::POLICY_SCOPE_USER,
                 policy::POLICY_SOURCE_PLATFORM, base::Value(value), nullptr);
    provider_.UpdateChromePolicy(policies);
    EXPECT_EQ(crux_wallet::IsAllowed(browser()->GetProfile()->GetPrefs()),
              !value);
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  void BlockVPNByPolicy(bool value) {
    policy::PolicyMap policies;
    policies.Set(policy::key::kCruxVPNDisabled, policy::POLICY_LEVEL_MANDATORY,
                 policy::POLICY_SCOPE_MACHINE, policy::POLICY_SOURCE_PLATFORM,
                 base::Value(value), nullptr);
    provider_.UpdateChromePolicy(policies);
    EXPECT_EQ(crux_vpn::IsCruxVPNDisabledByPolicy(
                  browser()->GetProfile()->GetPrefs()),
              value);
  }

  void SetPurchasedUserForCruxVPN(BrowserWindowInterface* browser,
                                   bool purchased) {
    auto* service =
        crux_vpn::CruxVpnServiceFactory::GetForProfile(browser->GetProfile());
    ASSERT_TRUE(!!service);
    auto target_state = purchased
                            ? crux_vpn::mojom::PurchasedState::PURCHASED
                            : crux_vpn::mojom::PurchasedState::NOT_PURCHASED;
    service->SetPurchasedStateForTesting(skus::GetDefaultEnvironment(),
                                         target_state);
    // Call explicitely to update vpn commands status because mojo works in
    // async way.
    static_cast<chrome::CruxBrowserCommandController*>(
        chrome::BrowserCommandController::From(browser))
        ->OnPurchasedStateChanged(target_state, std::nullopt);
  }

  void CheckCruxVPNCommands(BrowserWindowInterface* browser) {
    // Only IDC_CRUX_VPN_MENU command is changed based on purchased state.
    auto* command_controller = chrome::BrowserCommandController::From(browser);
    SetPurchasedUserForCruxVPN(browser, false);
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL));
    EXPECT_TRUE(command_controller->IsCommandEnabled(
        IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON));
    EXPECT_TRUE(
        command_controller->IsCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK));
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_ABOUT_CRUX_VPN));
    EXPECT_TRUE(
        command_controller->IsCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN));

    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CRUX_VPN_MENU));
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_CRUX_VPN));

    SetPurchasedUserForCruxVPN(browser, true);
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL));
    EXPECT_TRUE(command_controller->IsCommandEnabled(
        IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON));
    EXPECT_TRUE(
        command_controller->IsCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK));
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_ABOUT_CRUX_VPN));
    EXPECT_TRUE(
        command_controller->IsCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN));

    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_CRUX_VPN_MENU));
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_CRUX_VPN));
  }

  void CheckCruxVPNCommandsDisabledByPolicy(BrowserWindowInterface* browser) {
    auto* command_controller = chrome::BrowserCommandController::From(browser);
    SetPurchasedUserForCruxVPN(browser, false);
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL));
    EXPECT_FALSE(command_controller->IsCommandEnabled(
        IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON));
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK));
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_ABOUT_CRUX_VPN));
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN));

    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CRUX_VPN_MENU));
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_CRUX_VPN));

    SetPurchasedUserForCruxVPN(browser, true);
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_SHOW_CRUX_VPN_PANEL));
    EXPECT_FALSE(command_controller->IsCommandEnabled(
        IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON));
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_SEND_CRUX_VPN_FEEDBACK));
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_ABOUT_CRUX_VPN));
    EXPECT_FALSE(
        command_controller->IsCommandEnabled(IDC_MANAGE_CRUX_VPN_PLAN));

    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CRUX_VPN_MENU));
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_CRUX_VPN));
  }
#endif

#if defined(TOOLKIT_VIEWS)
  void WaitForSidePanelClose() {
    ASSERT_TRUE(base::test::RunUntil([&]() {
      return BrowserView::GetBrowserViewForBrowser(browser())
                 ->side_panel()
                 ->state() == SidePanel::State::kClosed;
    }));
  }
#endif  // #if defined(TOOLKIT_VIEWS)

  void WaitForPostedTasks() {
    // Post a dummy task in the current thread and wait for its completion so
    // that any already posted tasks are completed.
    base::RunLoop run_loop;
    base::SingleThreadTaskRunner::GetCurrentDefault()->PostTask(
        FROM_HERE, run_loop.QuitClosure());
    run_loop.Run();
  }

 private:
  policy::MockConfigurationPolicyProvider provider_;
  base::test::ScopedFeatureList scoped_feature_list_;
};

// Regular window
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsEnableTest) {
  // Test normal browser's crux commands status.
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  EXPECT_EQ(BUILDFLAG(ENABLE_CRUX_REWARDS),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE));
  EXPECT_EQ(BUILDFLAG(ENABLE_TOR), command_controller->IsCommandEnabled(
                                       IDC_NEW_OFFTHERECORD_WINDOW_TOR));

#if BUILDFLAG(ENABLE_CRUX_VPN)
  EXPECT_FALSE(crux_vpn::IsCruxVPNDisabledByPolicy(
      browser()->GetProfile()->GetPrefs()));
  CheckCruxVPNCommands(browser());
  BlockVPNByPolicy(true);
  CheckCruxVPNCommandsDisabledByPolicy(browser());
  BlockVPNByPolicy(false);
  CheckCruxVPNCommands(browser());
#endif

  EXPECT_EQ(syncer::IsSyncAllowedByFlag(),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_SYNC));

  EXPECT_EQ(BUILDFLAG(ENABLE_CRUX_WALLET),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));

  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_ADD_NEW_PROFILE));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_OPEN_GUEST_PROFILE));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER));

  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_SIDEBAR));

  // Bookmarks and reading list side panels are always available in a normal
  // window.
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_TOGGLE_BOOKMARKS_SIDE_PANEL));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_TOGGLE_READING_LIST_SIDE_PANEL));
}

// Create private browser and test its crux commands status.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsEnableTestPrivateWindow) {
  auto* private_browser = CreateIncognitoBrowser();
  auto* command_controller =
      chrome::BrowserCommandController::From(private_browser);

  EXPECT_EQ(BUILDFLAG(ENABLE_CRUX_REWARDS),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE));
  EXPECT_EQ(BUILDFLAG(ENABLE_TOR), command_controller->IsCommandEnabled(
                                       IDC_NEW_OFFTHERECORD_WINDOW_TOR));

  EXPECT_EQ(syncer::IsSyncAllowedByFlag(),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_SYNC));

  EXPECT_EQ(BUILDFLAG(ENABLE_CRUX_WALLET),
            command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));

  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_ADD_NEW_PROFILE));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_OPEN_GUEST_PROFILE));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER));
#if BUILDFLAG(ENABLE_AI_CHAT)
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
#endif
}

// Create guest browser and test its crux commands status.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsEnableTestGuestWindow) {
  ui_test_utils::BrowserCreatedObserver browser_creation_observer;
  profiles::SwitchToGuestProfile(base::DoNothing());

  BrowserWindowInterface* guest_browser = browser_creation_observer.Wait();
  DCHECK(guest_browser);
  EXPECT_TRUE(guest_browser->GetProfile()->IsGuestSession());
  auto* command_controller =
      chrome::BrowserCommandController::From(guest_browser);
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

#if BUILDFLAG(ENABLE_TOR)
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE));
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_OFFTHERECORD_WINDOW_TOR));
#endif

  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_SYNC));

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));
#endif
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_ADD_NEW_PROFILE));
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_OPEN_GUEST_PROFILE));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER));
#if BUILDFLAG(ENABLE_AI_CHAT)
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
#endif
}

// Launch tor window and check its command status.
#if BUILDFLAG(ENABLE_TOR)
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsEnableTestPrivateTorWindow) {
  ui_test_utils::BrowserCreatedObserver tor_browser_creation_observer;
  crux::NewOffTheRecordWindowTor(browser());
  BrowserWindowInterface* tor_browser = tor_browser_creation_observer.Wait();
  DCHECK(tor_browser);
  EXPECT_TRUE(tor_browser->GetProfile()->IsTor());
  auto* command_controller =
      chrome::BrowserCommandController::From(tor_browser);
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_NEW_OFFTHERECORD_WINDOW_TOR));

  if (syncer::IsSyncAllowedByFlag()) {
    EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_SYNC));
  } else {
    EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_SYNC));
  }

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));
#endif
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_ADD_NEW_PROFILE));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_OPEN_GUEST_PROFILE));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER));
#if BUILDFLAG(ENABLE_AI_CHAT)
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
#endif

  // Check tor commands when tor is disabled.
  TorProfileServiceFactory::SetTorDisabled(true);
  command_controller = chrome::BrowserCommandController::From(browser());
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE));
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_NEW_OFFTHERECORD_WINDOW_TOR));
}
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       ToggleAIChat_ControlledByPolicy) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  // Sanity check policy is enabled by default
  EXPECT_TRUE(ai_chat::IsAIChatEnabled(browser()->GetProfile()->GetPrefs()));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
  // When AI Chat is blocked by policy, the commands should not be available
  BlockAIChatByPolicy(true);
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
  // When AI Chat is unblocked by policy, the commands should become available
  BlockAIChatByPolicy(false);
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_AI_CHAT));
}
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       RewardsButton_HiddenWhenDisabledByPolicy) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  // Sanity check Rewards is enabled by default.
  EXPECT_TRUE(crux_rewards::IsSupported(browser()->GetProfile()->GetPrefs()));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

  // When Rewards is disabled by policy, the app menu entry (and, downstream,
  // the location bar button) should become unavailable, even though the
  // window/command controller was already created before the policy change.
  BlockRewardsByPolicy(true);
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));

  // Once the policy is lifted, the entry should become available again.
  BlockRewardsByPolicy(false);
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_REWARDS));
}
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       WalletButton_HiddenWhenDisabledByPolicy) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  // Sanity check Wallet is allowed by default.
  EXPECT_TRUE(crux_wallet::IsAllowed(browser()->GetProfile()->GetPrefs()));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET_PANEL));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_CLOSE_CRUX_WALLET_PANEL));

  // When Wallet is disabled by policy, the app menu entry should become
  // unavailable, even though the window/command controller was already
  // created before the policy change.
  BlockWalletByPolicy(true);
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET_PANEL));
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_CLOSE_CRUX_WALLET_PANEL));

  // Once the policy is lifted, the entry should become available again.
  BlockWalletByPolicy(false);
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_SHOW_CRUX_WALLET_PANEL));
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_CLOSE_CRUX_WALLET_PANEL));
}
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsCloseTabsToLeft) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  // Browser starts with a single about:blank page. Shouldn't be able to close
  // tabs to the left because there's nothing to the left.
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_TABS_TO_LEFT));

  GURL t1 = GURL("https://example.com");
  chrome::AddTabAt(browser(), t1, 1, true);
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_TABS_TO_LEFT));
  EXPECT_EQ(2, browser()->tab_strip_model()->count());

  // Open a 3rd tab in the background, so t1 is still focused
  GURL t2 = GURL("https://foo.com");
  chrome::AddTabAt(browser(), t2, 2, false);
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_TABS_TO_LEFT));
  EXPECT_EQ(3, browser()->tab_strip_model()->count());

  command_controller->ExecuteCommand(IDC_WINDOW_CLOSE_TABS_TO_LEFT);
  EXPECT_EQ(2, browser()->tab_strip_model()->count());

  EXPECT_EQ(t1,
            browser()->tab_strip_model()->GetWebContentsAt(0)->GetVisibleURL());
  EXPECT_EQ(t2,
            browser()->tab_strip_model()->GetWebContentsAt(1)->GetVisibleURL());
}

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsCloseUnpinnedTabs) {
  auto* tsm = browser()->tab_strip_model();
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  // Should start with one open tab which isn't pinned.
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS));

  tsm->SetTabPinned(0, true);
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS));

  GURL unpinned("https://example.com");
  chrome::AddTabAt(browser(), unpinned, 1, false);
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS));

  GURL will_pin("https://will.pin");
  chrome::AddTabAt(browser(), will_pin, 2, true);
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS));

  tsm->SetTabPinned(2, true);
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_WINDOW_CLOSE_UNPINNED_TABS));

  EXPECT_EQ(3, tsm->count());

  command_controller->ExecuteCommand(IDC_WINDOW_CLOSE_UNPINNED_TABS);
  EXPECT_EQ(2, tsm->count());

  for (int i = 0; i < tsm->count(); ++i) {
    EXPECT_TRUE(tsm->IsTabPinned(i));
  }

  EXPECT_EQ(GURL("about:blank"), tsm->GetWebContentsAt(0)->GetVisibleURL());
  EXPECT_EQ(will_pin, tsm->GetWebContentsAt(1)->GetVisibleURL());
}

// The element picker (and its command controller) is desktop-only.
#if !BUILDFLAG(IS_ANDROID)
class CruxBrowserCommandControllerElementPickerTest
    : public CruxBrowserCommandControllerTest {
 public:
  CruxBrowserCommandControllerElementPickerTest() {
    scoped_features_.InitAndEnableFeature(
        crux_shields::features::kCruxShieldsElementPicker);
  }
  ~CruxBrowserCommandControllerElementPickerTest() override = default;

 private:
  base::test::ScopedFeatureList scoped_features_;
};

// The "Block elements" command (IDC_BLOCK_ELEMENTS) launches the element
// picker, which can only run on http(s) pages. It should be enabled only while
// such a page is active, and follow same-tab navigations.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerElementPickerTest,
                       EnabledOnlyOnHttpPages) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  // The initial tab isn't an http(s) page, so the command starts disabled.
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_BLOCK_ELEMENTS));

  // Navigating to an http(s) page enables the command.
  embedded_test_server()->ServeFilesFromSourceDirectory("chrome/test/data");
  ASSERT_TRUE(embedded_test_server()->Start());
  ASSERT_TRUE(ui_test_utils::NavigateToURL(
      browser(), embedded_test_server()->GetURL("/simple.html")));
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_BLOCK_ELEMENTS));

  // Navigating to a non-http(s) page (a WebUI page) disables it again.
  ASSERT_TRUE(
      ui_test_utils::NavigateToURL(browser(), GURL("chrome://version")));
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_BLOCK_ELEMENTS));
}

class CruxBrowserCommandControllerElementPickerDisabledTest
    : public CruxBrowserCommandControllerTest {
 public:
  CruxBrowserCommandControllerElementPickerDisabledTest() {
    scoped_features_.InitAndDisableFeature(
        crux_shields::features::kCruxShieldsElementPicker);
  }
  ~CruxBrowserCommandControllerElementPickerDisabledTest() override = default;

 private:
  base::test::ScopedFeatureList scoped_features_;
};

// When the element picker feature is disabled, the "Block elements" command
// (IDC_BLOCK_ELEMENTS) should never be available, even on http(s) pages.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerElementPickerDisabledTest,
                       CommandUnavailableWhenFeatureDisabled) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  // Disabled on the initial (non-http) tab.
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_BLOCK_ELEMENTS));

  // Still disabled after navigating to an http(s) page.
  embedded_test_server()->ServeFilesFromSourceDirectory("chrome/test/data");
  ASSERT_TRUE(embedded_test_server()->Start());
  ASSERT_TRUE(ui_test_utils::NavigateToURL(
      browser(), embedded_test_server()->GetURL("/simple.html")));
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_BLOCK_ELEMENTS));
}
#endif  // !BUILDFLAG(IS_ANDROID)

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       QuickCommandsDisabledForPopupWindow) {
  auto* popup = CreateBrowserWindow(BrowserWindowCreateParams(
      BrowserWindowInterface::TYPE_POPUP, browser()->GetProfile(), true));
  chrome::AddTabAt(popup, GURL("about:blank"), -1, true);
  BrowserWindow::FromBrowser(popup)->Show();

  // IDC_COMMANDER (Quick commands) should be disabled in popup windows
  // because the omnibox is read-only.
  EXPECT_FALSE(chrome::BrowserCommandController::From(popup)->IsCommandEnabled(
      IDC_COMMANDER));
}

// Closes every duplicate across the whole tab strip, keeping the first
// occurrence of each URL.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsCloseAllDuplicateTabs) {
  auto* tsm = browser()->tab_strip_model();
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  // Start with a single about:blank tab, so there are no duplicates.
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS));

  const GURL a("https://a.com/");
  const GURL b("https://b.com/");

  // Two distinct URLs, so there are still no duplicates.
  chrome::AddTabAt(browser(), a, -1, false);
  chrome::AddTabAt(browser(), b, -1, false);
  EXPECT_EQ(3, tsm->count());
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS));

  // Add duplicates of both URLs, so the command becomes enabled.
  chrome::AddTabAt(browser(), a, -1, false);
  chrome::AddTabAt(browser(), b, -1, false);
  chrome::AddTabAt(browser(), a, -1, false);
  EXPECT_EQ(6, tsm->count());
  EXPECT_TRUE(
      command_controller->IsCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS));

  command_controller->ExecuteCommand(IDC_CLOSE_ALL_DUPLICATE_TABS);

  // Closing a WebContents can be asynchronous, so wait until the duplicates
  // have actually been removed.
  ASSERT_TRUE(base::test::RunUntil([&]() { return tsm->count() == 3; }));

  // The first occurrence of each URL is kept, preserving the original order.
  EXPECT_EQ(GURL("about:blank"), tsm->GetWebContentsAt(0)->GetVisibleURL());
  EXPECT_EQ(a, tsm->GetWebContentsAt(1)->GetVisibleURL());
  EXPECT_EQ(b, tsm->GetWebContentsAt(2)->GetVisibleURL());

  // No duplicates remain, so the command is disabled again.
  EXPECT_FALSE(
      command_controller->IsCommandEnabled(IDC_CLOSE_ALL_DUPLICATE_TABS));
}

// Closes only the duplicates of the active tab, leaving other duplicate groups
// untouched.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsCloseDuplicatesOfActiveTab) {
  auto* tsm = browser()->tab_strip_model();
  auto* command_controller = chrome::BrowserCommandController::From(browser());

  // The lone active about:blank tab has no duplicates.
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CLOSE_DUPLICATE_TABS));

  const GURL a("https://a.com/");
  const GURL b("https://b.com/");

  // Open 'a' in the foreground so it becomes the active tab, plus a 'b' tab.
  chrome::AddTabAt(browser(), a, -1, true);
  chrome::AddTabAt(browser(), b, -1, false);
  ASSERT_EQ(a, tsm->GetActiveWebContents()->GetVisibleURL());
  // The active tab has no duplicate yet.
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CLOSE_DUPLICATE_TABS));

  // Add a duplicate of the active tab ('a') and of the inactive 'b' tab.
  chrome::AddTabAt(browser(), a, 3, false);
  chrome::AddTabAt(browser(), b, 4, false);
  EXPECT_EQ(5, tsm->count());
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_CLOSE_DUPLICATE_TABS));

  command_controller->ExecuteCommand(IDC_CLOSE_DUPLICATE_TABS);

  // Only the duplicate of the active tab is closed; the 'b' duplicates remain.
  ASSERT_TRUE(base::test::RunUntil([&]() { return tsm->count() == 4; }));
  EXPECT_FALSE(command_controller->IsCommandEnabled(IDC_CLOSE_DUPLICATE_TABS));

  // The first (original) about:blank tab is left untouched.
  EXPECT_EQ(GURL("about:blank"), tsm->GetWebContentsAt(0)->GetVisibleURL());

  int a_count = 0;
  int b_count = 0;
  for (int i = 0; i < tsm->count(); ++i) {
    const GURL url = tsm->GetWebContentsAt(i)->GetVisibleURL();
    if (url == a) {
      ++a_count;
    } else if (url == b) {
      ++b_count;
    }
  }
  EXPECT_EQ(1, a_count);
  EXPECT_EQ(2, b_count);
}

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsAddAllToNewGroup) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  auto* tsm = browser()->tab_strip_model();

  // This test sometimes crashes on exit. The stack trace shows that when
  // InProcessBrowserTest::QuitBrowsers is executing it triggers
  // TabGroupSyncService to initialize in order to save the tab groups. In the
  // process of doing that the TabGroupSyncService attempts to retrieve Browser*
  // which has already been destroyed and CHECKs. Initializing
  // TabGroupSyncService early here is an attempt to prevent the race between
  // the service being initialized and the browser being destroyed.
  tab_groups::TabGroupSyncService* service =
      tab_groups::TabGroupSyncServiceFactory::GetForProfile(
          browser()->GetProfile());
  ASSERT_TRUE(service);
  service->SetIsInitializedForTesting(true);
  EXPECT_EQ(0u, service->GetAllGroups().size());

  GURL url("https://example.com");
  chrome::AddTabAt(browser(), url, 1, false);
  chrome::AddTabAt(browser(), url, 2, false);
  chrome::AddTabAt(browser(), url, 3, false);
  chrome::AddTabAt(browser(), url, 4, false);

  EXPECT_EQ(5, tsm->count());
  command_controller->ExecuteCommand(IDC_WINDOW_ADD_ALL_TABS_TO_NEW_GROUP);
  EXPECT_EQ(5, tsm->count());
  // Make sure TabGroupSyncService completed all its tasks so that it doesn't
  // have to wait on anything when the test exits.
  WaitForPostedTasks();
  EXPECT_EQ(1u, service->GetAllGroups().size());

  // All tabs should have the same group.
  auto group = tsm->GetTabGroupForTab(0);
  EXPECT_TRUE(group.has_value());

  for (int i = 1; i < tsm->count(); ++i) {
    EXPECT_EQ(group, tsm->GetTabGroupForTab(i));
  }
}

#if defined(TOOLKIT_VIEWS) && BUILDFLAG(ENABLE_AI_CHAT)
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsToggleAIChat) {
  SidePanelEntryKey ai_chat_key =
      SidePanelEntry::Key(SidePanelEntryId::kChatUI);
  auto* side_panel_coordinator = SidePanelCoordinator::From(browser());
  ASSERT_TRUE(base::test::RunUntil([&]() {
    return BrowserView::GetBrowserViewForBrowser(browser())
               ->side_panel()
               ->state() == SidePanel::State::kClosed;
  }));

  // initially no panel is showing
  EXPECT_FALSE(side_panel_coordinator->IsSidePanelEntryShowing(ai_chat_key));
  // after command, ai chat panel is showing
  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_AI_CHAT);
  EXPECT_TRUE(side_panel_coordinator->IsSidePanelEntryShowing(ai_chat_key));
  // after command again, no panel is showing
  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_AI_CHAT);
  WaitForSidePanelClose();
  EXPECT_FALSE(side_panel_coordinator->IsSidePanelEntryShowing(ai_chat_key));

  // open a different side panel
  SidePanelEntryKey bookmarks_key =
      SidePanelEntry::Key(SidePanelEntryId::kBookmarks);
  side_panel_coordinator->Toggle(bookmarks_key,
                                 SidePanelOpenTrigger::kToolbarButton);
  // after command, ai chat panel is showing
  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_AI_CHAT);
  EXPECT_TRUE(side_panel_coordinator->IsSidePanelEntryShowing(ai_chat_key));
  // after command again, no panel is showing
  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_AI_CHAT);
  WaitForSidePanelClose();
  EXPECT_FALSE(side_panel_coordinator->IsSidePanelEntryShowing(ai_chat_key));
}
#endif

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       CruxCommandsToggleVerticalTabs) {
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_VERTICAL_TABS));
  auto* vtc = VerticalTabController::From(browser());
  ASSERT_FALSE(vtc->ShouldShowCruxVerticalTabs());

  // Enable Vertical tabs
  command_controller->ExecuteCommand(IDC_TOGGLE_VERTICAL_TABS);
  ASSERT_TRUE(vtc->ShouldShowCruxVerticalTabs());

  // Toggle back
  command_controller->ExecuteCommand(IDC_TOGGLE_VERTICAL_TABS);
  ASSERT_FALSE(vtc->ShouldShowCruxVerticalTabs());
}

#if BUILDFLAG(IS_MAC)
// On macOS, vertical tabs can't be switched in place while the window is
// fullscreen. IDC_TOGGLE_VERTICAL_TABS stays enabled there and is deferred
// until the window leaves fullscreen (see VerticalTabToggleInFullscreen).
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       VerticalTabToggleEnabledState) {
  // Real macOS fullscreen transitions are unreliable on bots.
  ui::test::ScopedFakeNSWindowFullscreen fake_fullscreen;
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  EXPECT_FALSE(BrowserWindow::FromBrowser(browser())->IsFullscreen());
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_VERTICAL_TABS));
  EXPECT_TRUE(tabs::utils::IsVerticalTabToggleEnabled(browser()));

  // Enter browser fullscreen.
  ui_test_utils::ToggleFullscreenModeAndWait(browser());
  ASSERT_TRUE(BrowserWindow::FromBrowser(browser())->IsFullscreen());
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_VERTICAL_TABS));
  EXPECT_FALSE(tabs::utils::IsVerticalTabToggleEnabled(browser()));

  // Exit fullscreen.
  ui_test_utils::ToggleFullscreenModeAndWait(browser());
  ASSERT_FALSE(BrowserWindow::FromBrowser(browser())->IsFullscreen());
  EXPECT_TRUE(command_controller->IsCommandEnabled(IDC_TOGGLE_VERTICAL_TABS));
  EXPECT_TRUE(tabs::utils::IsVerticalTabToggleEnabled(browser()));
}

// Like upstream Chrome does for its own vertical tabs, toggling vertical tabs
// in fullscreen shows a toast and switches the tab strip once the window
// leaves fullscreen.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerTest,
                       VerticalTabToggleInFullscreen) {
  // Real macOS fullscreen transitions are unreliable on bots.
  ui::test::ScopedFakeNSWindowFullscreen fake_fullscreen;
  auto* command_controller = chrome::BrowserCommandController::From(browser());
  auto* vtc = VerticalTabController::From(browser());
  auto* prefs = browser()->GetProfile()->GetPrefs();
  auto* toast_controller = ToastController::From(browser());
  ASSERT_TRUE(toast_controller);
  ASSERT_FALSE(vtc->ShouldShowCruxVerticalTabs());

  auto set_fullscreen = [&](bool fullscreen) {
    ui_test_utils::ToggleFullscreenModeAndWait(browser());
    ASSERT_EQ(fullscreen,
              BrowserWindow::FromBrowser(browser())->IsFullscreen());
    // Run the task posted to apply a pending toggle, if any.
    base::RunLoop run_loop;
    base::SequencedTaskRunner::GetCurrentDefault()->PostTask(
        FROM_HERE, run_loop.QuitClosure());
    run_loop.Run();
  };
  auto wait_for_toast = [&](ToastId id) {
    return base::test::RunUntil(
        [&] { return toast_controller->GetCurrentToastId() == id; });
  };

  // Toggling in fullscreen doesn't switch the tab strip yet, but shows a toast.
  set_fullscreen(true);
  EXPECT_TRUE(ImmersiveModeController::From(browser())->IsEnabled());
  command_controller->ExecuteCommand(IDC_TOGGLE_VERTICAL_TABS);
  EXPECT_TRUE(wait_for_toast(ToastId::kTabStripSwitchDelayedVertical));
  EXPECT_FALSE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));
  EXPECT_FALSE(vtc->ShouldShowCruxVerticalTabs());

  // Toggling again repeats the same request rather than cancelling it, as
  // nothing shows the pending switch.
  command_controller->ExecuteCommand(IDC_TOGGLE_VERTICAL_TABS);
  EXPECT_EQ(ToastId::kTabStripSwitchDelayedVertical,
            toast_controller->GetCurrentToastId());
  EXPECT_FALSE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));

  // The pending switch is applied when the window leaves fullscreen.
  set_fullscreen(false);
  EXPECT_TRUE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));
  EXPECT_TRUE(vtc->ShouldShowCruxVerticalTabs());

  // Same the other way around. Immersive fullscreen isn't used with vertical
  // tabs.
  set_fullscreen(true);
  EXPECT_FALSE(ImmersiveModeController::From(browser())->IsEnabled());
  command_controller->ExecuteCommand(IDC_TOGGLE_VERTICAL_TABS);
  EXPECT_TRUE(wait_for_toast(ToastId::kTabStripSwitchDelayedHorizontal));
  EXPECT_TRUE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));
  EXPECT_TRUE(vtc->ShouldShowCruxVerticalTabs());
  set_fullscreen(false);
  EXPECT_FALSE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));
  EXPECT_FALSE(vtc->ShouldShowCruxVerticalTabs());
}

// The vertical tabs toggle on the settings page does the same in fullscreen.
// The page part is the CruxAppearanceTabsFullscreen suite in
// chromium_src/chrome/test/data/webui/settings/appearance_page_test.ts.
class CruxAppearanceTabsFullscreenWebUITest : public WebUIMochaBrowserTest {
 protected:
  CruxAppearanceTabsFullscreenWebUITest() {
    set_test_loader_host(chrome::kChromeUISettingsHost);
  }
};

IN_PROC_BROWSER_TEST_F(CruxAppearanceTabsFullscreenWebUITest,
                       VerticalTabToggleFromSettings) {
  // Real macOS fullscreen transitions are unreliable on bots.
  ui::test::ScopedFakeNSWindowFullscreen fake_fullscreen;
  auto* prefs = browser()->GetProfile()->GetPrefs();
  auto* toast_controller = ToastController::From(browser());
  ASSERT_TRUE(toast_controller);

  ui_test_utils::ToggleFullscreenModeAndWait(browser());
  ASSERT_TRUE(BrowserWindow::FromBrowser(browser())->IsFullscreen());

  // Clicks the toggle, which shows a toast instead of switching.
  RunTest("settings/appearance_page_test.js",
          "runMochaSuite('CruxAppearanceTabsFullscreen')");
  EXPECT_TRUE(base::test::RunUntil([&] {
    return toast_controller->GetCurrentToastId() ==
           ToastId::kTabStripSwitchDelayedVertical;
  }));
  EXPECT_FALSE(prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled));

  // The switch is applied once the window leaves fullscreen.
  ui_test_utils::ToggleFullscreenModeAndWait(browser());
  ASSERT_FALSE(BrowserWindow::FromBrowser(browser())->IsFullscreen());
  EXPECT_TRUE(base::test::RunUntil(
      [&] { return prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled); }));
}
#endif

class CruxBrowserCommandControllerWithSideBySideTest
    : public CruxBrowserCommandControllerTest {
 public:
  CruxBrowserCommandControllerWithSideBySideTest() {}
  ~CruxBrowserCommandControllerWithSideBySideTest() override = default;

  TabStripModel* tab_strip_model() { return browser()->tab_strip_model(); }

  CommandUpdater* command_updater() {
    return chrome::BrowserCommandController::From(browser());
  }
};

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerWithSideBySideTest,
                       SplitViewCommandsTest) {
  chrome::AddTabAt(browser(), GURL(), -1, /*foreground*/ true);
  ASSERT_EQ(2, tab_strip_model()->count());
  EXPECT_EQ(1, tab_strip_model()->active_index());

  // When active tab is not split tab, only |IDC_NEW_SPLIT_VIEW|
  // command is enabled.
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // When active tab is split tab, only |IDC_BREAK_TILE| and
  // |IDC_SWAP_SPLIT_VIEW| commands are enabled.
  command_updater()->ExecuteCommand(IDC_NEW_SPLIT_VIEW);
  EXPECT_EQ(3, tab_strip_model()->count());
  EXPECT_EQ(2, tab_strip_model()->active_index());
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // Only |IDC_NEW_SPLIT_VIEW| is enabled after removing split tabs from active
  // tab.
  command_updater()->ExecuteCommand(IDC_BREAK_TILE);
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // |IDC_TILE_TABS| is enabled after selecting two tabs at index 0 and 1.
  tab_strip_model()->ActivateTabAt(0);
  tab_strip_model()->SelectTabAt(1);
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // |IDC_TILE_TABS| is disabled if selected tabs count is not 2.
  tab_strip_model()->SelectTabAt(2);
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));
  tab_strip_model()->DeselectTabAt(2);
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // Create split tabs with two selected tabs at index 0 and 1.
  //  When active tab is split tab, only |IDC_BREAK_TILE| and
  // |IDC_SWAP_SPLIT_VIEW| commands are enabled.
  command_updater()->ExecuteCommand(IDC_TILE_TABS);
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));

  // Swap doesn't change commands status.
  command_updater()->ExecuteCommand(IDC_SWAP_SPLIT_VIEW);
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_NEW_SPLIT_VIEW));
  EXPECT_FALSE(chrome::IsCommandEnabled(browser(), IDC_TILE_TABS));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_BREAK_TILE));
  EXPECT_TRUE(chrome::IsCommandEnabled(browser(), IDC_SWAP_SPLIT_VIEW));
}

class CruxBrowserCommandControllerFocusModeTest
    : public CruxBrowserCommandControllerTest {
 public:
  CruxBrowserCommandControllerFocusModeTest() {
    scoped_features_.InitWithFeatures({features::kCruxFocusMode}, {});
  }
  ~CruxBrowserCommandControllerFocusModeTest() override = default;

 private:
  base::test::ScopedFeatureList scoped_features_;
};

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerFocusModeTest,
                       FocusModeToggle) {
  auto* controller = FocusModeController::From(browser());
  ASSERT_TRUE(controller);

  EXPECT_FALSE(controller->IsEnabled());

  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_FOCUS_MODE);
  EXPECT_TRUE(controller->IsEnabled());

  chrome::BrowserCommandController::From(browser())->ExecuteCommand(
      IDC_TOGGLE_FOCUS_MODE);
  EXPECT_FALSE(controller->IsEnabled());
}

IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerFocusModeTest,
                       FocusModeDisabledForPopupWindow) {
  auto* popup = CreateBrowserWindow(BrowserWindowCreateParams(
      BrowserWindowInterface::TYPE_POPUP, browser()->GetProfile(), true));
  chrome::AddTabAt(popup, GURL("about:blank"), -1, true);
  BrowserWindow::FromBrowser(popup)->Show();
  EXPECT_FALSE(chrome::BrowserCommandController::From(popup)->IsCommandEnabled(
      IDC_TOGGLE_FOCUS_MODE));
}

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
class CruxBrowserCommandControllerWithEmailAliasesTest
    : public CruxBrowserCommandControllerTest {
 public:
  CruxBrowserCommandControllerWithEmailAliasesTest() {
    scoped_features_.InitWithFeatures(
        {email_aliases::features::kEmailAliases,
         crux_account::features::CruxAccountFeatureForTesting()},
        {});
  }
  ~CruxBrowserCommandControllerWithEmailAliasesTest() override = default;

 private:
  base::test::ScopedFeatureList scoped_features_;
};

// Check that the email aliases settings page opens when the command is
// executed and the promo has already been shown.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerWithEmailAliasesTest,
                       EmailAliasesOpensSettings) {
  // Mark the promo as already shown so the command navigates directly to
  // settings instead of showing the promo dialog first.
  browser()->GetProfile()->GetPrefs()->SetBoolean(
      email_aliases::prefs::kPromoShown, true);

  auto* command_controller = chrome::BrowserCommandController::From(browser());
  ASSERT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_EMAIL_ALIASES));
  command_controller->ExecuteCommand(IDC_SHOW_EMAIL_ALIASES);
  ASSERT_TRUE(base::test::RunUntil([&]() {
    return browser()
               ->tab_strip_model()
               ->GetActiveWebContents()
               ->GetVisibleURL() == chrome::GetSettingsUrl("email-aliases");
  }));
}

// Check that closing the promo dialog navigates to the email aliases settings
// page.
IN_PROC_BROWSER_TEST_F(CruxBrowserCommandControllerWithEmailAliasesTest,
                       EmailAliasesPromoClosedOpensSettings) {
  // kPromoShown defaults to false, so the command shows the promo dialog first.
  // Prevent it from auto-closing on focus loss during the test.
  email_aliases::EmailAliasesController::DisableAutoCloseBubbleForTesting(true);
  absl::Cleanup restore_auto_close = [] {
    email_aliases::EmailAliasesController::DisableAutoCloseBubbleForTesting(
        false);
  };

  auto* command_controller = chrome::BrowserCommandController::From(browser());
  ASSERT_TRUE(command_controller->IsCommandEnabled(IDC_SHOW_EMAIL_ALIASES));
  command_controller->ExecuteCommand(IDC_SHOW_EMAIL_ALIASES);

  auto* controller = email_aliases::EmailAliasesController::From(browser());
  ASSERT_NE(nullptr, controller->GetBubbleForTesting());

  // Closing navigates to settings.
  controller->CloseBubble();

  ASSERT_TRUE(base::test::RunUntil([&]() {
    return browser()
               ->tab_strip_model()
               ->GetActiveWebContents()
               ->GetVisibleURL() == chrome::GetSettingsUrl("email-aliases");
  }));

  // Continue to show the promo until the first login
  EXPECT_FALSE(browser()->GetProfile()->GetPrefs()->GetBoolean(
      email_aliases::prefs::kPromoShown));
}
#endif  // BUILDFLAG(ENABLE_EMAIL_ALIASES)

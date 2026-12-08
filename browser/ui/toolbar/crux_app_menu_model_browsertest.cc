/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/toolbar/crux_app_menu_model.h"

#include <algorithm>
#include <optional>
#include <vector>

#include "base/check.h"
#include "base/functional/callback_helpers.h"
#include "base/test/scoped_feature_list.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/enterprise/browser_management/management_service_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_window.h"
#include "chrome/browser/ui/tabs/recent_tabs_sub_menu_model.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/toolbar/toolbar_view.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "components/policy/core/common/management/scoped_management_service_override_for_testing.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/test_utils.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/browser/ui/crux_browser_command_controller.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/tor/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/features.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/features.h"
#endif

class CruxAppMenuModelBrowserTest : public InProcessBrowserTest {
 public:
  CruxAppMenuModelBrowserTest() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
    scoped_feature_list_.InitWithFeatures(
        {skus::features::kSkusFeature, crux_vpn::features::kCruxVPN}, {});
#endif
  }

#if BUILDFLAG(ENABLE_CRUX_VPN)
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

  base::test::ScopedFeatureList scoped_feature_list_;
#endif

  void RunCommandFromAppMenuModel(BrowserWindowInterface* browser,
                                  int command_id) {
    auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser);
    CruxAppMenuModel model(browser_view->toolbar(), browser);
    model.Init();
    model.ExecuteCommand(command_id, /*event_flags=*/0);
  }
};

void CheckCommandsAreDisabledInMenuModel(
    ui::SimpleMenuModel* model,
    const std::vector<int>& disabled_commands) {
  for (int id : disabled_commands) {
    EXPECT_FALSE(model->GetIndexOfCommandId(id).has_value());
  }
}

void CheckCommandsAreDisabledInMenuModel(
    BrowserWindowInterface* browser,
    const std::vector<int>& disabled_commands) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser);
  CruxAppMenuModel model(browser_view->toolbar(), browser);
  model.Init();
  CheckCommandsAreDisabledInMenuModel(&model, disabled_commands);
}

void CheckCommandsAreInOrderInMenuModel(
    ui::SimpleMenuModel* model,
    const std::vector<int>& commands_in_order) {
  std::vector<size_t> commands_index;
  for (int id : commands_in_order) {
    std::optional<size_t> index = model->GetIndexOfCommandId(id);
    EXPECT_TRUE(index.has_value());
    commands_index.push_back(index.value());
  }
  EXPECT_TRUE(
      std::is_sorted(std::begin(commands_index), std::end(commands_index)));
}

void CheckCommandsAreInOrderInMenuModel(
    BrowserWindowInterface* browser,
    const std::vector<int>& commands_in_order) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser);
  CruxAppMenuModel model(browser_view->toolbar(), browser);
  model.Init();
  CheckCommandsAreInOrderInMenuModel(&model, commands_in_order);
}

IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest, CommandsExecutionTest) {
  RunCommandFromAppMenuModel(CreateIncognitoBrowser(),
                             IDC_EXTENSIONS_SUBMENU_MANAGE_EXTENSIONS);
}

IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest, MenuOrderTest) {
  auto* view = BrowserView::GetBrowserViewForBrowser(browser());
  CruxAppMenuModel model(view->toolbar(), browser());
  model.Init();
  const std::vector<int> expected = {
      CruxAppMenuModel::kProfileMenuPlaceholder,
      IDC_OPEN_GUEST_PROFILE,
      IDC_MANAGE_CHROME_PROFILES,
      -1,
      IDC_NEW_TAB,
      IDC_NEW_INCOGNITO_WINDOW,
      -1,
      IDC_SHOW_TAB_LAYOUT_MENU,
      IDC_SHOW_CRUX_MOUSE_SETTINGS,
      IDC_MANAGE_EXTENSIONS,
      -1,
      CruxAppMenuModel::kPasswordsAndAutofillMenuPlaceholder,
      CruxAppMenuModel::kRecentTabsMenuPlaceholder,
      CruxAppMenuModel::kBookmarksMenuPlaceholder,
      IDC_SHOW_DOWNLOADS,
      -1,
      CruxAppMenuModel::kZoomMenuPlaceholder,
      -1,
      IDC_PRINT,
      CruxAppMenuModel::kSaveAndShareMenuPlaceholder,
      IDC_FIND,
      -1,
      IDC_OPTIONS};
  ASSERT_EQ(model.GetItemCount(), expected.size());
  for (size_t i = 0; i < expected.size(); ++i) {
    EXPECT_EQ(model.GetCommandIdAt(i), expected[i]) << i;
  }
  auto* profiles = model.GetSubmenuModelAt(0);
  ASSERT_TRUE(profiles);
  EXPECT_GE(profiles->GetItemCount(), 1u);
  for (size_t i = 0; i < profiles->GetItemCount(); ++i) {
    EXPECT_EQ(profiles->GetTypeAt(i), ui::MenuModel::TYPE_CHECK);
  }
}

IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest,
                       PrivateTabReusesPrivateWindow) {
  auto* private_browser = CreateIncognitoBrowser();
  const int count = private_browser->GetTabStripModel()->count();
  RunCommandFromAppMenuModel(browser(), IDC_NEW_INCOGNITO_WINDOW);
  EXPECT_EQ(private_browser->GetTabStripModel()->count(), count + 1);
}

#if BUILDFLAG(ENABLE_CRUX_VPN)
// Check vpn menu based on purchased status.
IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest, CruxVPNMenuTest) {
  std::vector<int> commands_enabled_for_non_purchased = {
      IDC_SHOW_CRUX_VPN_PANEL,
  };
  std::vector<int> commands_disabled_for_non_purchased = {
      IDC_CRUX_VPN_MENU,
  };

  SetPurchasedUserForCruxVPN(browser(), false);
  CheckCommandsAreInOrderInMenuModel(browser(),
                                     commands_enabled_for_non_purchased);
  CheckCommandsAreDisabledInMenuModel(browser(),
                                      commands_disabled_for_non_purchased);

  std::vector<int> commands_enabled_for_purchased = {
      IDC_CRUX_VPN_MENU,
  };
  std::vector<int> commands_disabled_for_purchased = {
      IDC_SHOW_CRUX_VPN_PANEL,
  };

  SetPurchasedUserForCruxVPN(browser(), true);
  CheckCommandsAreInOrderInMenuModel(browser(), commands_enabled_for_purchased);
  CheckCommandsAreDisabledInMenuModel(browser(),
                                      commands_disabled_for_purchased);
}
#endif

IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest, ShareAndSaveSubmenuTest) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  CruxAppMenuModel model(browser_view->toolbar(), browser());
  model.Init();

  ui::SimpleMenuModel* save_and_share_model =
      static_cast<ui::SimpleMenuModel*>(model.GetSubmenuModelAt(
          model
              .GetIndexOfCommandId(
                  CruxAppMenuModel::kSaveAndShareMenuPlaceholder)
              .value()));
  ASSERT_TRUE(save_and_share_model);

  // Check that the Screenshot menu item is present in the Save and Share
  // submenu after "Save Page As..." menu item.
  const auto screenshot_index =
      save_and_share_model->GetIndexOfCommandId(IDC_SHARING_HUB_SCREENSHOT);
  const auto save_page_as_index =
      save_and_share_model->GetIndexOfCommandId(IDC_SAVE_PAGE);
  ASSERT_TRUE(screenshot_index.has_value());
  ASSERT_TRUE(save_page_as_index.has_value());
  EXPECT_EQ(screenshot_index.value(), save_page_as_index.value() + 1);
}

void CheckMenuIcons(ui::MenuModel* menu,
                    int submenu_depth,
                    std::u16string path = u"") {
  for (size_t i = 0; i < menu->GetItemCount(); ++i) {
    auto command_id = menu->GetCommandIdAt(i);
    // Skip separators, headers, & commands which deliberately have no icons
    if (command_id == -1 || command_id == -2 ||
        command_id == RecentTabsSubMenuModel::
                          GetDisabledRecentlyClosedHeaderCommandId()) {
      continue;
    }

    auto label = menu->GetLabelAt(i);
    auto icon = menu->GetIconAt(i);
    EXPECT_FALSE(icon.IsEmpty())
        << "\"" << path << label << "\"" << " for Command Id: " << command_id
        << " (at index " << i << ") has no icon";

    if (auto* submenu = menu->GetSubmenuModelAt(i)) {
      if (submenu_depth > 0) {
        CheckMenuIcons(submenu, submenu_depth - 1, path + label + +u" > ");
      }
    }
  }
}

IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest, MenuItemsHaveIcons) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  CruxAppMenuModel model(browser_view->toolbar(), browser());
  model.Init();

  CheckMenuIcons(&model, 1);
}

// Upstream adds a Chrome Enterprise release notes link for managed browsers on
// Linux; Crux removes it.
IN_PROC_BROWSER_TEST_F(CruxAppMenuModelBrowserTest,
                       NoEnterpriseReleaseNotesWhenManaged) {
  policy::ScopedManagementServiceOverrideForTesting profile_management(
      policy::ManagementServiceFactory::GetForProfile(browser()->GetProfile()),
      policy::EnterpriseManagementAuthority::CLOUD_DOMAIN);

  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  CruxAppMenuModel model(browser_view->toolbar(), browser());
  model.Init();

  EXPECT_FALSE(model.GetIndexOfCommandId(IDC_SHOW_MANAGEMENT_PAGE).has_value());
  EXPECT_FALSE(model.GetIndexOfCommandId(IDC_CHROME_ENTERPRISE_RELEASE_NOTES)
                   .has_value());
}

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
class CruxAppMenuModelBrowserTestForEmailAliases
    : public InProcessBrowserTest,
      public testing::WithParamInterface<bool> {
 public:
  CruxAppMenuModelBrowserTestForEmailAliases() {
    if (IsEmailAliasesEnabled()) {
      scoped_feature_list_.InitWithFeatures(
          {email_aliases::features::kEmailAliases,
           crux_account::features::CruxAccountFeatureForTesting()},
          {});
    }
  }

  bool IsEmailAliasesEnabled() const { return GetParam(); }

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
};

IN_PROC_BROWSER_TEST_P(CruxAppMenuModelBrowserTestForEmailAliases,
                       EmailAliasesMenuInsertion) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  CruxAppMenuModel model(browser_view->toolbar(), browser());
  model.Init();

  ui::SimpleMenuModel* autofill_menu_model =
      static_cast<ui::SimpleMenuModel*>(model.GetSubmenuModelAt(
          model
              .GetIndexOfCommandId(
                  CruxAppMenuModel::kPasswordsAndAutofillMenuPlaceholder)
              .value()));
  ASSERT_TRUE(autofill_menu_model);

  bool present =
      autofill_menu_model->GetIndexOfCommandId(IDC_SHOW_EMAIL_ALIASES)
          .has_value();
  EXPECT_FALSE(present);
}

INSTANTIATE_TEST_SUITE_P(All,
                         CruxAppMenuModelBrowserTestForEmailAliases,
                         testing::Bool());
#endif  // BUILDFLAG(ENABLE_EMAIL_ALIASES)

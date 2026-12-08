/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <optional>

#include "base/test/scoped_feature_list.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/themes/theme_service.h"
#include "chrome/browser/themes/theme_service_factory.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/toolbar/app_menu_icon_controller.h"
#include "chrome/browser/ui/ui_features.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/toolbar/app_menu.h"
#include "chrome/browser/ui/views/toolbar/browser_app_menu_button.h"
#include "chrome/browser/ui/views/toolbar/toolbar_view.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/test_utils.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/ui/crux_browser_command_controller.h"
#include "crux/browser/ui/toolbar/crux_app_menu_model.h"
#include "crux/browser/ui/views/toolbar/crux_browser_app_menu_button.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/skus/common/features.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "ui/base/ui_base_features.h"
#include "ui/color/color_provider.h"
#include "ui/views/controls/button/toggle_button.h"
#include "ui/views/controls/menu/menu_item_view.h"
#include "ui/views/controls/menu/menu_runner.h"
#include "ui/views/view_utils.h"

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/features.h"
#endif

class CruxAppMenuBrowserTest : public InProcessBrowserTest {
 public:
  CruxAppMenuBrowserTest() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
    scoped_feature_list_.InitWithFeatures(
        {skus::features::kSkusFeature, crux_vpn::features::kCruxVPN}, {});
#endif
  }

  ~CruxAppMenuBrowserTest() override = default;

  BrowserAppMenuButton* menu_button() {
    return BrowserView::GetBrowserViewForBrowser(browser())
        ->toolbar()
        ->app_menu_button();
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
};

class CruxAppMenuRoutingBrowserTest : public CruxAppMenuBrowserTest,
                                      public testing::WithParamInterface<bool> {
 public:
  CruxAppMenuRoutingBrowserTest() {
    menu_features_.InitWithFeatureState(features::kAppMenuGlowUp, GetParam());
  }

 private:
  base::test::ScopedFeatureList menu_features_;
};

IN_PROC_BROWSER_TEST_P(CruxAppMenuRoutingBrowserTest,
                       ToolbarButtonAlwaysOpensCruxMenu) {
  auto* button = menu_button();
  button->ShowMenu();
  ASSERT_TRUE(button->IsMenuShowing());
  ASSERT_TRUE(button->app_menu_model());
  EXPECT_FALSE(button->action_app_menu());
  auto* model = button->app_menu_model();
  ASSERT_GE(model->GetItemCount(), 3u);
  EXPECT_EQ(model->GetCommandIdAt(0),
            CruxAppMenuModel::kProfileMenuPlaceholder);
  EXPECT_EQ(model->GetCommandIdAt(1), IDC_OPEN_GUEST_PROFILE);
  EXPECT_EQ(model->GetCommandIdAt(2), IDC_MANAGE_CHROME_PROFILES);
  EXPECT_FALSE(model->GetIndexOfCommandId(IDC_NEW_WINDOW));
  EXPECT_TRUE(model->GetIndexOfCommandId(IDC_SHOW_TAB_LAYOUT_MENU));
  EXPECT_TRUE(model->GetIndexOfCommandId(IDC_SHOW_CRUX_MOUSE_SETTINGS));
  button->CloseMenu();
}

INSTANTIATE_TEST_SUITE_P(AllMenuImplementations,
                         CruxAppMenuRoutingBrowserTest,
                         testing::Bool());

IN_PROC_BROWSER_TEST_F(CruxAppMenuBrowserTest, AppMenuButtonUpgradeAlertTest) {
  // Check property for our style.
  auto* crux_menu_button =
      static_cast<CruxBrowserAppMenuButton*>(menu_button());
  EXPECT_TRUE(crux_menu_button->ShouldPaintBorder());
  EXPECT_TRUE(crux_menu_button->ShouldBlendHighlightColor());

  // Check our highlight color.
  auto* theme_service =
      ThemeServiceFactory::GetForProfile(browser()->GetProfile());
  theme_service->SetBrowserColorScheme(
      ThemeService::BrowserColorScheme::kLight);
  EXPECT_EQ(crux_menu_button->GetHighlightColor(), std::nullopt);
  // Severity colors are Nala primitives, picked by contrast with the toolbar.
  const ui::ColorProvider* color_provider =
      crux_menu_button->GetColorProvider();
  crux_menu_button->SetTypeAndSeverity(
      {AppMenuIconController::IconType::kUpgradeNotification,
       AppMenuIconController::Severity::kLow});
  EXPECT_EQ(crux_menu_button->GetHighlightColor(),
            color_provider->GetColor(nala::kColorPrimitiveGreen20));
  crux_menu_button->SetTypeAndSeverity(
      {AppMenuIconController::IconType::kUpgradeNotification,
       AppMenuIconController::Severity::kMedium});
  EXPECT_EQ(crux_menu_button->GetHighlightColor(),
            color_provider->GetColor(nala::kColorPrimitiveYellow30));
  crux_menu_button->SetTypeAndSeverity(
      {AppMenuIconController::IconType::kUpgradeNotification,
       AppMenuIconController::Severity::kHigh});
  EXPECT_EQ(crux_menu_button->GetHighlightColor(),
            color_provider->GetColor(nala::kColorPrimitiveRed35));

  EXPECT_EQ(GetLayoutConstant(LayoutConstant::kToolbarButtonHeight),
            crux_menu_button->height());
  EXPECT_EQ(::GetLayoutInsets(TOOLBAR_BUTTON), crux_menu_button->GetInsets());
}

#if BUILDFLAG(ENABLE_CRUX_VPN)
// Check toggle menu item has additional toggle button for purchased user.
IN_PROC_BROWSER_TEST_F(CruxAppMenuBrowserTest, PurchasedVPN) {
  SetPurchasedUserForCruxVPN(browser(), true);
  menu_button()->ShowMenu();
  views::MenuItemView* menu_root = menu_button()->app_menu()->root_menu_item();
  auto* toggle_menu_item = menu_root->GetMenuItemByID(IDC_TOGGLE_CRUX_VPN);
  ASSERT_TRUE(!!toggle_menu_item);
  const int last_item_index = toggle_menu_item->children().size() - 1;
  auto* toggle_button = views::AsViewClass<views::ToggleButton>(
      toggle_menu_item->children()[last_item_index]);
  ASSERT_NE(nullptr, toggle_button);
}

// Check app menu has show vpn panel menu item for not purchased user.
IN_PROC_BROWSER_TEST_F(CruxAppMenuBrowserTest, NotPurchasedVPN) {
  SetPurchasedUserForCruxVPN(browser(), false);
  menu_button()->ShowMenu();
  views::MenuItemView* menu_root = menu_button()->app_menu()->root_menu_item();
  EXPECT_TRUE(!!menu_root->GetMenuItemByID(IDC_SHOW_CRUX_VPN_PANEL));
}
#endif

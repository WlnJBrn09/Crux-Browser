/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/tabs/crux_tab_strip.h"

#include "base/test/scoped_feature_list.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/views/frame/crux_browser_view.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/tabs/features.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/tabs/tab_strip.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_test.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "ui/views/view_utils.h"

namespace {

CruxTabStrip* GetCruxTabStrip(BrowserWindowInterface* browser) {
  return views::AsViewClass<CruxTabStrip>(
      CruxBrowserView::GetBrowserViewForBrowser(browser)
          ->horizontal_tab_strip_for_testing());
}

}  // namespace

class CruxTabStripGetTabMinWidthModeBrowserTest : public InProcessBrowserTest {
 public:
  CruxTabStripGetTabMinWidthModeBrowserTest() {
    scoped_feature_list_.InitAndEnableFeature(tabs::kCruxScrollableTabStrip);
  }

  PrefService* prefs() { return browser()->GetProfile()->GetPrefs(); }

  CruxTabStrip* tab_strip() { return GetCruxTabStrip(browser()); }

 protected:
  base::test::ScopedFeatureList scoped_feature_list_;
};

IN_PROC_BROWSER_TEST_F(CruxTabStripGetTabMinWidthModeBrowserTest,
                       GetTabMinWidthMode_ReturnsDefaultWhenScrollablePrefOff) {
  PrefService* profile_prefs = prefs();
  profile_prefs->SetBoolean(crux_tabs::kScrollableHorizontalTabStrip, false);
  profile_prefs->SetInteger(
      crux_tabs::kTabMinWidthMode,
      static_cast<int>(crux_tabs::TabMinWidthMode::kLarge));

  EXPECT_EQ(crux_tabs::TabMinWidthMode::kDefault,
            tab_strip()->GetTabMinWidthMode());
}

IN_PROC_BROWSER_TEST_F(
    CruxTabStripGetTabMinWidthModeBrowserTest,
    GetTabMinWidthMode_ReturnsPrefValueWhenScrollablePrefOn) {
  PrefService* profile_prefs = prefs();
  profile_prefs->SetBoolean(crux_tabs::kScrollableHorizontalTabStrip, true);
  profile_prefs->SetInteger(
      crux_tabs::kTabMinWidthMode,
      static_cast<int>(crux_tabs::TabMinWidthMode::kMedium));

  EXPECT_EQ(crux_tabs::TabMinWidthMode::kMedium,
            tab_strip()->GetTabMinWidthMode());
}

class CruxTabStripGetTabMinWidthModeFeatureDisabledBrowserTest
    : public InProcessBrowserTest {
 public:
  CruxTabStripGetTabMinWidthModeFeatureDisabledBrowserTest() {
    scoped_feature_list_.InitAndDisableFeature(tabs::kCruxScrollableTabStrip);
  }

  PrefService* prefs() { return browser()->GetProfile()->GetPrefs(); }

  CruxTabStrip* tab_strip() { return GetCruxTabStrip(browser()); }

 protected:
  base::test::ScopedFeatureList scoped_feature_list_;
};

IN_PROC_BROWSER_TEST_F(
    CruxTabStripGetTabMinWidthModeFeatureDisabledBrowserTest,
    GetTabMinWidthMode_ReturnsDefaultWhenFeatureDisabled) {
  PrefService* profile_prefs = prefs();
  profile_prefs->SetBoolean(crux_tabs::kScrollableHorizontalTabStrip, true);
  profile_prefs->SetInteger(
      crux_tabs::kTabMinWidthMode,
      static_cast<int>(crux_tabs::TabMinWidthMode::kLarge));

  EXPECT_EQ(crux_tabs::TabMinWidthMode::kDefault,
            tab_strip()->GetTabMinWidthMode());
}

using CruxTabStripCompactModeBrowserTest = InProcessBrowserTest;

// Verifies that toggling the compact pref at runtime resizes the tab strip.
IN_PROC_BROWSER_TEST_F(CruxTabStripCompactModeBrowserTest,
                       ResizesWithCompactModeToggle) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser());
  auto* local_state = g_browser_process->local_state();

  auto tab_strip_height = [&]() {
    return browser_view->tab_strip_view()->height();
  };

  local_state->SetBoolean(crux_tabs::kCompactHorizontalTabs, false);
  browser_view->InvalidateLayout();
  RunScheduledLayouts();
  const int default_height = tab_strip_height();
  EXPECT_EQ(default_height, GetLayoutConstant(LayoutConstant::kTabStripHeight));

  local_state->SetBoolean(crux_tabs::kCompactHorizontalTabs, true);
  RunScheduledLayouts();
  const int compact_height = tab_strip_height();
  EXPECT_EQ(compact_height, GetLayoutConstant(LayoutConstant::kTabStripHeight));
  EXPECT_LT(compact_height, default_height);

  local_state->SetBoolean(crux_tabs::kCompactHorizontalTabs, false);
  RunScheduledLayouts();
  EXPECT_EQ(tab_strip_height(),
            GetLayoutConstant(LayoutConstant::kTabStripHeight));
}

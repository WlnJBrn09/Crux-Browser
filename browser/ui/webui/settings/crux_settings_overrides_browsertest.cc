// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/common/webui_url_constants.h"
#include "chrome/test/base/web_ui_mocha_browser_test.h"
#include "content/public/test/browser_test.h"

// The suites live in chromium_src/chrome/test/data/webui/settings/. They check
// that Crux's overrides of the Lit settings elements still apply, as they do
// so silently when upstream changes an element.
class CruxSettingsOverridesWebUITest : public WebUIMochaBrowserTest {
 protected:
  CruxSettingsOverridesWebUITest() {
    set_test_loader_host(chrome::kChromeUISettingsHost);
  }
};

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, Menu) {
  RunTest("settings/settings_menu_test.js",
          "runMochaSuite('CruxSettingsMenu')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, UI) {
  RunTest("settings/settings_ui_test.js", "runMochaSuite('CruxSettingsUI')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, AppearancePage) {
  RunTest("settings/appearance_page_test.js",
          "runMochaSuite('CruxAppearancePage')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, AutofillPage) {
  RunTest("settings/autofill_page_test.js",
          "runMochaSuite('CruxAutofillPage')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, ResetProfileDialog) {
  RunTest("settings/reset_page_test.js",
          "runMochaSuite('CruxResetProfileDialog')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, SyncControls) {
  RunTest("settings/people_page_sync_controls_test.js",
          "runMochaSuite('CruxSyncControls')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, PrivacyPage) {
  RunTest("settings/privacy_page_test.js", "runMochaSuite('CruxPrivacyPage')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest,
                       ClearBrowsingDataOnExitPage) {
  RunTest("settings/clear_browsing_data_dialog_test.js",
          "runMochaSuite('CruxClearBrowsingDataOnExitPage')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, MemoryPage) {
  RunTest("settings/memory_page_test.js", "runMochaSuite('CruxMemoryPage')");
}

IN_PROC_BROWSER_TEST_F(CruxSettingsOverridesWebUITest, ProfilesPage) {
  RunTest("settings/settings_main_test.js",
          "runMochaSuite('CruxProfilesPage')");
}

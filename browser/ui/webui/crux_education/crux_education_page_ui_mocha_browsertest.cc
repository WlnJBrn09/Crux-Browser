/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/constants/webui_url_constants.h"
#include "chrome/test/base/web_ui_mocha_browser_test.h"
#include "content/public/test/browser_test.h"

class CruxEducationAppTest : public WebUIMochaBrowserTest {
 protected:
  CruxEducationAppTest() { set_test_loader_host(kCruxGettingStartedHost); }
};

IN_PROC_BROWSER_TEST_F(CruxEducationAppTest, All) {
  RunTest("crux/crux_education/crux_education_app_test.js", "mocha.run()");
}

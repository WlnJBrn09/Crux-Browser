/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/test/scoped_feature_list.h"
#include "crux/app/crux_command_ids.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/skus/common/features.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/test/test_browser_dialog.h"
#include "content/public/test/browser_test.h"

class CruxVPNControllerTest : public DialogBrowserTest {
 public:
  CruxVPNControllerTest() {
    scoped_feature_list_.InitWithFeatures(
        {skus::features::kSkusFeature, crux_vpn::features::kCruxVPN}, {});
  }

  ~CruxVPNControllerTest() override = default;

  // TestBrowserUi:
  void ShowUi(const std::string& name) override {
    chrome::BrowserCommandController::From(browser())->ExecuteCommand(
        IDC_SHOW_CRUX_VPN_PANEL);
  }

  base::test::ScopedFeatureList scoped_feature_list_;
};

IN_PROC_BROWSER_TEST_F(CruxVPNControllerTest, InvokeUi_Dialog) {
  ShowAndVerifyUi();
}

// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "base/test/scoped_feature_list.h"
#include "crux/browser/ui/webui/custom_profile_image/features.h"
#include "chrome/common/webui_url_constants.h"
#include "chrome/test/base/web_ui_mocha_browser_test.h"
#include "content/public/test/browser_test.h"

namespace {

class CruxProfileCustomizationWebUITest : public WebUIMochaBrowserTest {
 protected:
  explicit CruxProfileCustomizationWebUITest(bool feature_enabled) {
    scoped_feature_list_.InitWithFeatureState(
        custom_profile_image::features::kCruxCustomProfileImage,
        feature_enabled);
    set_test_loader_host(chrome::kChromeUIProfileCustomizationHost);
  }

 private:
  base::test::ScopedFeatureList scoped_feature_list_;
};

class CruxProfileCustomizationFeatureDisabledWebUITest
    : public CruxProfileCustomizationWebUITest {
 public:
  CruxProfileCustomizationFeatureDisabledWebUITest()
      : CruxProfileCustomizationWebUITest(false) {}
};

class CruxProfileCustomizationFeatureEnabledWebUITest
    : public CruxProfileCustomizationWebUITest {
 public:
  CruxProfileCustomizationFeatureEnabledWebUITest()
      : CruxProfileCustomizationWebUITest(true) {}
};

IN_PROC_BROWSER_TEST_F(CruxProfileCustomizationFeatureDisabledWebUITest,
                       DoesNotRenderCustomProfileImageRow) {
  RunTest("signin/profile_customization_test.js",
          "runMochaSuite('CruxProfileCustomizationFeatureDisabledTests')");
}

IN_PROC_BROWSER_TEST_F(CruxProfileCustomizationFeatureEnabledWebUITest,
                       RendersAndUsesCustomProfileImageRow) {
  RunTest("signin/profile_customization_test.js",
          "runMochaSuite('CruxProfileCustomizationFeatureEnabledTests')");
}

IN_PROC_BROWSER_TEST_F(CruxProfileCustomizationFeatureEnabledWebUITest,
                       PreservesLocalProfileCreation) {
  RunTest("signin/profile_customization_test.js",
          "runMochaSuite('LocalProfileCreationTest')");
}

}  // namespace

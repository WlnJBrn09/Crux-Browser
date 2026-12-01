/* Copyright (c) 2018 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/test/base/crux_unit_test_suite.h"

#include "crux/common/resource_bundle_helper.h"
#include "crux/components/constants/crux_paths.h"
#include "build/build_config.h"
#include "chrome/install_static/product_install_details.h"
#include "chrome/test/base/chrome_unit_test_suite.h"

CruxUnitTestSuite::CruxUnitTestSuite(int argc, char** argv)
    : ChromeUnitTestSuite(argc, argv) {}

void CruxUnitTestSuite::Initialize() {
#if BUILDFLAG(IS_WIN) && defined(OFFICIAL_BUILD)
  // When ChromeExtensionsBrowserClient is initialized, it needs
  install_static::InitializeProductDetailsForPrimaryModule();
#endif
  // This will also add Crux resources bundle via chromium_src override.
  ChromeUnitTestSuite::Initialize();

}

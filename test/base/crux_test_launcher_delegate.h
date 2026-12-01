/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_TEST_BASE_CRUX_TEST_LAUNCHER_DELEGATE_H_
#define CRUX_TEST_BASE_CRUX_TEST_LAUNCHER_DELEGATE_H_

#include "build/build_config.h"
#include "chrome/test/base/chrome_test_launcher.h"

class CruxTestLauncherDelegate : public ChromeTestLauncherDelegate {
 public:
  // Does not take ownership of ChromeTestSuiteRunner.
  explicit CruxTestLauncherDelegate(ChromeTestSuiteRunner* runner);
  CruxTestLauncherDelegate(const CruxTestLauncherDelegate&) = delete;
  CruxTestLauncherDelegate& operator=(const CruxTestLauncherDelegate&) =
      delete;
  ~CruxTestLauncherDelegate() override;
};

#endif  // CRUX_TEST_BASE_CRUX_TEST_LAUNCHER_DELEGATE_H_

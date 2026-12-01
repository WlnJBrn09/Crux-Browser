/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_APP_CRUX_MAIN_DELEGATE_H_
#define CRUX_APP_CRUX_MAIN_DELEGATE_H_

#include <optional>

#include "base/gtest_prod_util.h"
#include "chrome/app/chrome_main_delegate.h"

class CruxMainDelegateUnitTest;

// Chrome implementation of ContentMainDelegate.
class CruxMainDelegate : public ChromeMainDelegate {
 public:
  CruxMainDelegate(const CruxMainDelegate&) = delete;
  CruxMainDelegate& operator=(const CruxMainDelegate&) = delete;
#if BUILDFLAG(IS_ANDROID)
  CruxMainDelegate();
#endif

  // `timestamps.exe_entry_point_ticks` is the time at which the main function
  // of the executable was entered. On Windows, StartupTimestamps contains
  // timing information for calls to base::PreReadFile. `timestamps`' lifetime
  // does not need to last beyond the constructor call.
  explicit CruxMainDelegate(const StartupTimestamps& timestamps);
  ~CruxMainDelegate() override;

 protected:
  // content::ContentMainDelegate implementation:
  content::ContentBrowserClient* CreateContentBrowserClient() override;
  content::ContentRendererClient* CreateContentRendererClient() override;
  content::ContentUtilityClient* CreateContentUtilityClient() override;
  std::optional<int> BasicStartupComplete() override;
  void PreSandboxStartup() override;
  std::optional<int> PostEarlyInitialization(
      ChromeMainDelegate::InvokedIn invoked_in) override;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxMainDelegateUnitTest,
                           DefaultCommandLineOverrides);
  FRIEND_TEST_ALL_PREFIXES(CruxMainDelegateUnitTest,
                           OverrideSwitchFromCommandLine);

  static void AppendCommandLineOptions();
};

#endif  // CRUX_APP_CRUX_MAIN_DELEGATE_H_

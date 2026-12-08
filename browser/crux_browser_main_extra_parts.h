/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_H_
#define CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_H_

#include <memory>

#include "base/compiler_specific.h"
#include "build/build_config.h"
#include "chrome/browser/chrome_browser_main.h"
#include "chrome/browser/chrome_browser_main_extra_parts.h"

#if BUILDFLAG(IS_LINUX)
namespace crux {
class SystemThemeWatcher;
}
#endif

#if BUILDFLAG(IS_LINUX) && BUILDFLAG(IS_OZONE)
namespace crux_mouse {
class CruxMouseController;
}
#endif

class CruxBrowserMainExtraParts : public ChromeBrowserMainExtraParts {
 public:
  CruxBrowserMainExtraParts();
  CruxBrowserMainExtraParts(const CruxBrowserMainExtraParts&) = delete;
  CruxBrowserMainExtraParts& operator=(const CruxBrowserMainExtraParts&) =
      delete;
  ~CruxBrowserMainExtraParts() override;

  // ChromeBrowserMainExtraParts overrides.
  void PreEarlyInitialization() override;
  void PostBrowserStart() override;
  void PreMainMessageLoopRun() override;
  void PreProfileInit() override;
  void PostMainMessageLoopRun() override;
  void PostDestroyThreads() override;

 private:
#if BUILDFLAG(IS_LINUX)
  std::unique_ptr<crux::SystemThemeWatcher> system_theme_watcher_;
#endif
#if BUILDFLAG(IS_LINUX) && BUILDFLAG(IS_OZONE)
  std::unique_ptr<crux_mouse::CruxMouseController> crux_mouse_controller_;
#endif
};

#endif  // CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_H_

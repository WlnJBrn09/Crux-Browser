/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_P3A_H_
#define CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_P3A_H_

#include "base/compiler_specific.h"
#include "base/memory/weak_ptr.h"
#include "chrome/browser/chrome_browser_main.h"
#include "chrome/browser/chrome_browser_main_extra_parts.h"

class CruxBrowserMainExtraPartsP3A : public ChromeBrowserMainExtraParts {
 public:
  CruxBrowserMainExtraPartsP3A();
  ~CruxBrowserMainExtraPartsP3A() override;

  CruxBrowserMainExtraPartsP3A(const CruxBrowserMainExtraPartsP3A&) = delete;
  CruxBrowserMainExtraPartsP3A& operator=(
      const CruxBrowserMainExtraPartsP3A&) = delete;

  // ChromeBrowserMainExtraParts override:
  void PostBrowserStart() override;
};

#endif  // CRUX_BROWSER_CRUX_BROWSER_MAIN_EXTRA_PARTS_P3A_H_

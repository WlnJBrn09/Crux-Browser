/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_TABS_FEATURES_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_TABS_FEATURES_H_

#include <chrome/browser/ui/tabs/features.h>  // IWYU pragma: export

#include "base/feature_list.h"

namespace tabs {

#if BUILDFLAG(IS_LINUX)
// This flag controls the behavior of browser_default::kScrollEventChangesTab,
// which is true only when it's Linux.
BASE_DECLARE_FEATURE(kCruxChangeActiveTabOnScrollEvent);
#endif  // BUILDFLAG(IS_LINUX)

BASE_DECLARE_FEATURE(kCruxSharedPinnedTabs);

BASE_DECLARE_FEATURE(kCruxHorizontalTabsUpdate);

BASE_DECLARE_FEATURE(kCruxVerticalTabScrollBar);

BASE_DECLARE_FEATURE(kCruxVerticalTabHideCompletely);

BASE_DECLARE_FEATURE(kCruxTreeTab);

BASE_DECLARE_FEATURE(kCruxScrollableTabStrip);

BASE_DECLARE_FEATURE(kCruxBringAllTabsToThisWindow);

bool HorizontalTabsUpdateEnabled();

bool IsUpstreamVerticalTabsForceEnabled();

}  // namespace tabs

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_TABS_FEATURES_H_

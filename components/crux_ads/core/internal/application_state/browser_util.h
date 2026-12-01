/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_APPLICATION_STATE_BROWSER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_APPLICATION_STATE_BROWSER_UTIL_H_

#include <string>

namespace crux_ads {

std::string GetBrowserVersionNumber();

bool WasBrowserUpgraded();

// Clears the cached WasBrowserUpgraded result so the next call re-evaluates
// against the current BrowserVersion. Called by BrowserVersion::SetForTesting
// whenever a fake is installed or removed.
void ResetBrowserUpgradeCacheForTesting();  // IN-TEST

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_APPLICATION_STATE_BROWSER_UTIL_H_

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_browser_main_extra_parts_p3a.h"

#include "crux/browser/updater/features.h"
#include "crux/browser/updater/updater_p3a.h"
#include "chrome/browser/browser_process.h"
#include "chrome/common/chrome_constants.h"

CruxBrowserMainExtraPartsP3A::CruxBrowserMainExtraPartsP3A() = default;

CruxBrowserMainExtraPartsP3A::~CruxBrowserMainExtraPartsP3A() = default;

void CruxBrowserMainExtraPartsP3A::PostBrowserStart() {
  crux_updater::ReportLaunch(chrome::kChromeVersion,
                              crux_updater::ShouldUseOmaha4(),
                              g_browser_process->local_state());
}

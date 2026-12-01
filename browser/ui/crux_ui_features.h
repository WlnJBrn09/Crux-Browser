// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_CRUX_UI_FEATURES_H_
#define CRUX_BROWSER_UI_CRUX_UI_FEATURES_H_

#include "base/feature_list.h"
#include "build/build_config.h"

namespace features {

BASE_DECLARE_FEATURE(kCruxNtpSearchWidget);
BASE_DECLARE_FEATURE(kCruxFilledBookmarkFolderIcon);
BASE_DECLARE_FEATURE(kCruxToolbarsSmallIcons);
#if BUILDFLAG(IS_WIN)
BASE_DECLARE_FEATURE(kCruxWorkaroundNewWindowFlash);
#endif  // BUILDFLAG(IS_WIN)

BASE_DECLARE_FEATURE(kForcePopupToBeOpenedAsTab);

BASE_DECLARE_FEATURE(kCruxRecap);

}  // namespace features

#endif  // CRUX_BROWSER_UI_CRUX_UI_FEATURES_H_

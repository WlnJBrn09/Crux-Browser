// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/screenshot/features.h"

#include "base/feature_list.h"

namespace screenshot::features {

BASE_FEATURE(kCruxScreenshot, base::FEATURE_ENABLED_BY_DEFAULT);

bool IsScreenshotEnabled() {
  return base::FeatureList::IsEnabled(kCruxScreenshot);
}

}  // namespace screenshot::features

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_education/features.h"

namespace crux_education::features {

BASE_FEATURE(kShowGettingStartedPage,
             "CruxShowGettingStartedPage",
             base::FEATURE_DISABLED_BY_DEFAULT);

}  // namespace crux_education::features

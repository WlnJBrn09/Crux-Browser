/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_sync/features.h"

namespace crux_sync::features {

// Profiles are local only, so sync is off: no sync chain can be set up and
// nothing contacts a sync server.
BASE_FEATURE(kCruxSync, base::FEATURE_DISABLED_BY_DEFAULT);
BASE_FEATURE(kCruxSyncDefaultPasswords,
             base::FEATURE_ENABLED_BY_DEFAULT);

}  // namespace crux_sync::features

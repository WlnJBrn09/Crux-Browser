/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CONSTANTS_H_

#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

inline constexpr char kTraceEventCategory[] = "crux.ads";

inline constexpr char kDatabaseFilename[] = "database.sqlite";

// TODO(https://github.com/brave/brave-browser/issues/39795): Transition away
// from using JSON state to a more efficient data approach.
inline constexpr char kClientJsonFilename[] = "client.json";

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_ADS_CONSTANTS_H_

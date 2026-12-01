// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_FEATURES_H_

#include "base/feature_list.h"

namespace crux_wayback_machine::features {

// Automatically shows the Wayback Machine bubble when the current page is
// missing (for example, a 404).
BASE_DECLARE_FEATURE(kWaybackMachineAutoShowBubble);

// When enabled, allows the browser to automatically check the Wayback Machine
// for an archived version of a missing page.
BASE_DECLARE_FEATURE(kWaybackMachineAutoCheck);

}  // namespace crux_wayback_machine::features

#endif  // CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_FEATURES_H_

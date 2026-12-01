// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_wayback_machine/features.h"

namespace crux_wayback_machine::features {

BASE_FEATURE(kWaybackMachineAutoShowBubble, base::FEATURE_DISABLED_BY_DEFAULT);
BASE_FEATURE(kWaybackMachineAutoCheck, base::FEATURE_DISABLED_BY_DEFAULT);

}  // namespace crux_wayback_machine::features

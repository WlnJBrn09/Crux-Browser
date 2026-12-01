// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_CHROMIUM_SRC_CHROME_GRIT_GENERATED_RESOURCES_H_
#define CRUX_CHROMIUM_SRC_CHROME_GRIT_GENERATED_RESOURCES_H_

#include "crux/grit/crux_generated_resources.h"  // IWYU pragma: export

#include "../gen/chrome/grit/generated_resources.h"  // IWYU pragma: export

#undef IDS_PERMISSIONS_BUBBLE_PROMPT
// This overrides the upstream value and shouldn't be undef'ed
// CHROMIUM_SRC_NOLINT
#define IDS_PERMISSIONS_BUBBLE_PROMPT IDS_CRUX_PERMISSIONS_BUBBLE_PROMPT

#endif  // CRUX_CHROMIUM_SRC_CHROME_GRIT_GENERATED_RESOURCES_H_

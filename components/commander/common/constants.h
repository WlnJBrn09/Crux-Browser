// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_COMMANDER_COMMON_CONSTANTS_H_
#define CRUX_COMPONENTS_COMMANDER_COMMON_CONSTANTS_H_

#include <iterator>
#include <string_view>

#include "base/component_export.h"

namespace commander {

COMPONENT_EXPORT(COMMANDER_COMMON)
extern const std::u16string_view kCommandPrefix;

}  // namespace commander

#endif  // CRUX_COMPONENTS_COMMANDER_COMMON_CONSTANTS_H_

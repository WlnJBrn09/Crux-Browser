/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_ADS_UUIDS_ADS_UUIDS_COMMAND_LINE_SWITCH_PARSER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_ADS_UUIDS_ADS_UUIDS_COMMAND_LINE_SWITCH_PARSER_UTIL_H_

#include <string>

#include "base/containers/flat_map.h"

namespace crux_ads {

base::flat_map<std::string, bool> ParseAdsUuidsCommandLineSwitch();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMAND_LINE_SWITCHES_ADS_UUIDS_ADS_UUIDS_COMMAND_LINE_SWITCH_PARSER_UTIL_H_

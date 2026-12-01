/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_DATA_TYPES_H_
#define CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_DATA_TYPES_H_

#include <string>

namespace crux_vpn {

struct Hostname {
  std::string hostname;
  std::string display_name;
  bool is_offline;
  int capacity_score;
  bool smart_routing_enabled;
};

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_COMMON_CRUX_VPN_DATA_TYPES_H_

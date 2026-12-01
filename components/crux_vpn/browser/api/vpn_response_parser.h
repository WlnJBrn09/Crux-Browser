/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_VPN_RESPONSE_PARSER_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_VPN_RESPONSE_PARSER_H_

#include <string>

namespace base {
class Value;
}  // namespace base

namespace crux_vpn {

std::string ParseSubscriberCredentialFromJson(const base::Value& records_v,
                                              std::string* error);

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_VPN_RESPONSE_PARSER_H_

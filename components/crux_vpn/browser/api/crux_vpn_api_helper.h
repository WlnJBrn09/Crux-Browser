/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_CRUX_VPN_API_HELPER_H_
#define CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_CRUX_VPN_API_HELPER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/values.h"

namespace crux_vpn {

struct Hostname;

std::unique_ptr<Hostname> PickBestHostname(
    const std::vector<Hostname>& hostnames);
std::vector<Hostname> ParseHostnames(const base::ListValue& hostnames);
std::string GetTimeZoneName();
base::DictValue GetValueWithTicketInfos(
    const std::string& email,
    const std::string& subject,
    const std::string& body,
    const std::string& subscriber_credential,
    const std::string& timezone);

}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_BROWSER_API_CRUX_VPN_API_HELPER_H_

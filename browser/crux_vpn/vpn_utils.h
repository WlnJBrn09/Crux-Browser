/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_VPN_VPN_UTILS_H_
#define CRUX_BROWSER_CRUX_VPN_VPN_UTILS_H_

namespace content {
class BrowserContext;
}  // namespace content

namespace crux_vpn {

bool IsCruxVPNEnabled(content::BrowserContext* context);
bool IsAllowedForContext(content::BrowserContext* context);

}  // namespace crux_vpn

#endif  // CRUX_BROWSER_CRUX_VPN_VPN_UTILS_H_

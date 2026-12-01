/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_CRUX_NETWORK_AUDIT_TEST_HELPER_H_
#define CRUX_BROWSER_NET_CRUX_NETWORK_AUDIT_TEST_HELPER_H_

#include <string>
#include <vector>

namespace base {
class FilePath;
}  // namespace base

namespace crux {
// Verify that the netlog file was written, appears to be well formed, and
// includes the requested level of data.
void VerifyNetworkAuditLog(
    const base::FilePath& net_log_path,
    const base::FilePath& audit_results_path,
    const std::vector<std::string>& extra_allowed_prefixes);
}  // namespace crux

#endif  // CRUX_BROWSER_NET_CRUX_NETWORK_AUDIT_TEST_HELPER_H_

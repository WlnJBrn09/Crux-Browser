/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_VPN_APP_V2_HELPER_HELPER_APP_H_
#define CRUX_COMPONENTS_CRUX_VPN_APP_V2_HELPER_HELPER_APP_H_

namespace crux_vpn {
namespace v2 {

// The HelperApp class encapsulates the main application logic for the
// privileged Crux VPN helper process. It provides a stub method for running
// the main event loop.

class HelperApp final {
 public:
  HelperApp();
  ~HelperApp();

  HelperApp(const HelperApp&) = delete;
  HelperApp& operator=(const HelperApp&) = delete;

  // Runs the main event loop of the application. The return value is the exit
  // code of the application.
  int Run();
};

}  // namespace v2
}  // namespace crux_vpn

#endif  // CRUX_COMPONENTS_CRUX_VPN_APP_V2_HELPER_HELPER_APP_H_

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_SWITCHES_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_SWITCHES_H_

namespace crux_origin::switches {

// Skips the Crux Origin startup dialog. Only honored on Linux, where
// Crux Origin can be used without a purchase.
inline constexpr char kSkipOriginStartupDialog[] = "skip-origin-startup-dialog";

}  // namespace crux_origin::switches

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_SWITCHES_H_

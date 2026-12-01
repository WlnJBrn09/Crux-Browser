/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_CRUX_WAYBACK_MACHINE_UTILS_H_
#define CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_CRUX_WAYBACK_MACHINE_UTILS_H_

class GURL;
class PrefService;

bool IsWaybackMachineEnabledFor(const GURL& url);
bool IsWaybackMachineEnabled(PrefService* prefs);
GURL FixupWaybackQueryURL(const GURL& url);
bool ShouldCheckWaybackMachine(int response_code);

#endif  // CRUX_COMPONENTS_CRUX_WAYBACK_MACHINE_CRUX_WAYBACK_MACHINE_UTILS_H_

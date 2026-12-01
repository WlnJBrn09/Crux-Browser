/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CONSTANTS_CRUX_SERVICES_KEY_HELPER_H_
#define CRUX_COMPONENTS_CONSTANTS_CRUX_SERVICES_KEY_HELPER_H_

class GURL;

namespace crux {

bool ShouldAddCruxServicesKeyHeader(const GURL& url);

}  // namespace crux

#endif  // CRUX_COMPONENTS_CONSTANTS_CRUX_SERVICES_KEY_HELPER_H_

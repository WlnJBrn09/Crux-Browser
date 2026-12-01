/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_PROFILE_ID_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_PROFILE_ID_H_

#include <string>

#include "base/files/file_path.h"

namespace crux_origin {

// Creates a base64url encoded profile identifier for stable, safe identifier
std::string GetProfileId(const base::FilePath& profile_path);

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_PROFILE_ID_H_

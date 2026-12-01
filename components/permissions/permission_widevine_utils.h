/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_PERMISSIONS_PERMISSION_WIDEVINE_UTILS_H_
#define CRUX_COMPONENTS_PERMISSIONS_PERMISSION_WIDEVINE_UTILS_H_

#include <memory>
#include <vector>

namespace permissions {
class PermissionRequest;

bool HasWidevinePermissionRequest(
    const std::vector<std::unique_ptr<permissions::PermissionRequest>>&
        requests);

}  // namespace permissions

#endif  // CRUX_COMPONENTS_PERMISSIONS_PERMISSION_WIDEVINE_UTILS_H_

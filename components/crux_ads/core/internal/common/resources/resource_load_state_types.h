/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_RESOURCE_LOAD_STATE_TYPES_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_RESOURCE_LOAD_STATE_TYPES_H_

namespace crux_ads {

enum class ResourceLoadStateType {
  // Not yet loaded.
  kNotLoaded,

  // Exists, but failed to open, read, or parse.
  kFailedToLoad,

  // Exists and loaded successfully.
  kLoaded,
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_RESOURCES_RESOURCE_LOAD_STATE_TYPES_H_

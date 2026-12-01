/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_FEATURES_H_

#include "base/component_export.h"
#include "base/feature_list.h"

namespace crux_component_updater {

COMPONENT_EXPORT(CRUX_COMPONENT_UPDATER)
BASE_DECLARE_FEATURE(kUseDevUpdaterUrl);

}  // namespace crux_component_updater

#endif  // CRUX_COMPONENTS_CRUX_COMPONENT_UPDATER_BROWSER_FEATURES_H_

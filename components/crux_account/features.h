/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_FEATURES_H_

#include "base/feature_list.h"

class PrefService;

namespace crux_account::features {

bool IsCruxAccountEnabled();
bool IsCruxAccountEnabledForProfile(const PrefService& pref_service);

const base::Feature& CruxAccountFeatureForTesting();

}  // namespace crux_account::features

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_FEATURES_H_

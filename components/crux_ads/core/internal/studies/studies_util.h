/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_STUDIES_STUDIES_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_STUDIES_STUDIES_UTIL_H_

#include <optional>

#include "base/metrics/field_trial.h"

namespace crux_ads {

std::optional<base::FieldTrial::ActiveGroup> GetActiveFieldTrialStudyGroup();

void LogActiveFieldTrialStudyGroups();

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_STUDIES_STUDIES_UTIL_H_

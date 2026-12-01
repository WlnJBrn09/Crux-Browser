/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/features.h"

#include "base/feature_list.h"

namespace features {

// Use base::WeakPtr instead of std::shared_ptr for CruxRequestInfo.
// When enabled, CruxRequestInfo objects are owned by std::unique_ptr
// and non-owning references use base::WeakPtr for automatic null checking.
// When disabled (default), std::shared_ptr is used for both ownership
// and non-owning references (simpler but higher overhead).
// Templates should be removed along with this flag
// https://github.com/brave/brave-browser/issues/53065
BASE_FEATURE(kCruxRequestInfoUniquePtr, base::FEATURE_ENABLED_BY_DEFAULT);

}  // namespace features

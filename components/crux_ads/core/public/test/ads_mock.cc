/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/public/test/ads_mock.h"

namespace crux_ads::test {

AdsMock::AdsMock() = default;

AdsMock::~AdsMock() = default;

base::WeakPtr<AdsMock> AdsMock::GetWeakPtr() {
  return weak_ptr_factory_.GetWeakPtr();
}

}  // namespace crux_ads::test

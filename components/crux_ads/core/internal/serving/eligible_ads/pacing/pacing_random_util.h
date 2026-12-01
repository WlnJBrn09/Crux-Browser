/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_RANDOM_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_RANDOM_UTIL_H_

namespace crux_ads {

double GeneratePacingRandomNumber();

class ScopedPacingRandomNumberSetterForTesting final {
 public:
  explicit ScopedPacingRandomNumberSetterForTesting(double number);

  ScopedPacingRandomNumberSetterForTesting(
      const ScopedPacingRandomNumberSetterForTesting&) = delete;
  ScopedPacingRandomNumberSetterForTesting& operator=(
      const ScopedPacingRandomNumberSetterForTesting&) = delete;

  ~ScopedPacingRandomNumberSetterForTesting();
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_ELIGIBLE_ADS_PACING_PACING_RANDOM_UTIL_H_

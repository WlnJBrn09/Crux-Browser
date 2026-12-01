/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_OPERATING_SYSTEM_OPERATING_SYSTEM_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_OPERATING_SYSTEM_OPERATING_SYSTEM_H_

#include <string>

#include "crux/components/crux_ads/core/internal/common/operating_system/operating_system_types.h"

namespace crux_ads {

class OperatingSystem {
 public:
  static const OperatingSystem& GetInstance();

  static void SetForTesting(const OperatingSystem* operating_system);

  OperatingSystem();

  OperatingSystem(const OperatingSystem&) = delete;
  OperatingSystem& operator=(const OperatingSystem&) = delete;

  virtual ~OperatingSystem();

  virtual std::string GetName() const;
  virtual OperatingSystemType GetType() const;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_OPERATING_SYSTEM_OPERATING_SYSTEM_H_

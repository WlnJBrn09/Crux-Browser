/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/diagnostics/entries/device_id_diagnostic_entry.h"

#include "crux/components/crux_ads/core/internal/global_state/global_state.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom.h"

namespace crux_ads {

namespace {

constexpr char kName[] = "Device ID";
constexpr char kUnknown[] = "Unknown";

}  // namespace

DiagnosticEntryType DeviceIdDiagnosticEntry::GetType() const {
  return DiagnosticEntryType::kDeviceId;
}

std::string DeviceIdDiagnosticEntry::GetName() const {
  return kName;
}

std::string DeviceIdDiagnosticEntry::GetValue() const {
  const auto& sys_info = GlobalState::GetInstance()->SysInfo();
  const std::string& device_id = sys_info.device_id;

  if (device_id.empty()) {
    return kUnknown;
  }

  return device_id;
}

}  // namespace crux_ads

/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/webcompat_reporter/browser/fields.h"

#include "base/notreached.h"

namespace webcompat_reporter {

namespace {

constexpr char kAggressive[] = "aggressive";
constexpr char kStandard[] = "standard";
constexpr char kAllow[] = "allow";

}  // namespace

const char* GetAdBlockModeString(
    crux_shields::mojom::AdBlockMode ad_block_mode) {
  switch (ad_block_mode) {
    case crux_shields::mojom::AdBlockMode::AGGRESSIVE:
      return kAggressive;
    case crux_shields::mojom::AdBlockMode::STANDARD:
      return kStandard;
    case crux_shields::mojom::AdBlockMode::ALLOW:
      return kAllow;
  }
  NOTREACHED();
}

const char* GetFingerprintModeString(
    crux_shields::mojom::FingerprintMode fp_block_mode) {
  switch (fp_block_mode) {
    case crux_shields::mojom::FingerprintMode::STRICT_MODE:
      return kAggressive;
    case crux_shields::mojom::FingerprintMode::STANDARD_MODE:
      return kStandard;
    case crux_shields::mojom::FingerprintMode::ALLOW_MODE:
      return kAllow;
  }
  NOTREACHED();
}

}  // namespace webcompat_reporter

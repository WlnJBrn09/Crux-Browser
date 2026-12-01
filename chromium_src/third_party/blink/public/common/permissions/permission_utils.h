/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_COMMON_PERMISSIONS_PERMISSION_UTILS_H_
#define CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_COMMON_PERMISSIONS_PERMISSION_UTILS_H_

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

// clang-format off
#define NUM                         \
  CRUX_ADS,                        \
  CRUX_TRACKERS,                   \
  CRUX_HTTP_UPGRADABLE_RESOURCES,  \
  CRUX_FINGERPRINTING_V2,          \
  CRUX_SHIELDS,                    \
  CRUX_REFERRERS,                  \
  CRUX_COOKIES,                    \
  CRUX_SPEEDREADER,                \
  CRUX_ETHEREUM,                   \
  CRUX_SOLANA,                     \
  CRUX_GOOGLE_SIGN_IN,             \
  CRUX_OPEN_AI_CHAT,               \
  CRUX_CARDANO,                    \
  CRUX_POLKADOT,                   \
  NUM,                              \
  CRUX_MIN_VALUE = CRUX_ADS
// clang-format on

#include <third_party/blink/public/common/permissions/permission_utils.h>  // IWYU pragma: export
#undef NUM

#endif  // CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_COMMON_PERMISSIONS_PERMISSION_UTILS_H_

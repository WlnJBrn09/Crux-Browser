/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "content/browser/permissions/permission_controller_impl.h"

#include "content/browser/permissions/permission_util.h"
#include "third_party/blink/public/common/permissions/permission_utils.h"

#define NUM                                             \
  CRUX_ADS:                                            \
  case PermissionType::CRUX_TRACKERS:                  \
  case PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES: \
  case PermissionType::CRUX_FINGERPRINTING_V2:         \
  case PermissionType::CRUX_SHIELDS:                   \
  case PermissionType::CRUX_REFERRERS:                 \
  case PermissionType::CRUX_COOKIES:                   \
  case PermissionType::CRUX_SPEEDREADER:               \
  case PermissionType::CRUX_ETHEREUM:                  \
  case PermissionType::CRUX_SOLANA:                    \
  case PermissionType::CRUX_GOOGLE_SIGN_IN:            \
  case PermissionType::CRUX_OPEN_AI_CHAT:              \
  case PermissionType::CRUX_CARDANO:                   \
  case PermissionType::CRUX_POLKADOT:                  \
  case PermissionType::NUM

#include <content/browser/permissions/permission_controller_impl.cc>
#undef NUM

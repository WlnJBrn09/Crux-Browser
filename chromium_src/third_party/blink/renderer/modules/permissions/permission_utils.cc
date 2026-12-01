/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "third_party/blink/renderer/modules/permissions/permission_utils.h"

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "third_party/blink/renderer/core/workers/worker_global_scope.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_WEB_PRINTING_CASES \
  case PermissionName::CRUX_ETHEREUM:  \
    return "crux_ethereum";            \
  case PermissionName::CRUX_SOLANA:    \
    return "crux_solana";              \
  case PermissionName::CRUX_CARDANO:   \
    return "crux_cardano";             \
  case PermissionName::CRUX_POLKADOT:  \
    return "crux_polkadot";
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_WEB_PRINTING_CASES \
  case PermissionName::CRUX_ETHEREUM:  \
  case PermissionName::CRUX_SOLANA:    \
  case PermissionName::CRUX_CARDANO:   \
  case PermissionName::CRUX_POLKADOT:  \
    NOTREACHED();
#endif

#define WEB_PRINTING                                    \
  CRUX_ADS:                                            \
  return "crux_ads";                                   \
  case PermissionName::CRUX_TRACKERS:                  \
    return "crux_trackers";                            \
  case PermissionName::CRUX_HTTP_UPGRADABLE_RESOURCES: \
    return "crux_http_upgradable_resources";           \
  case PermissionName::CRUX_FINGERPRINTING_V2:         \
    return "crux_fingerprinting_v2";                   \
  case PermissionName::CRUX_SHIELDS:                   \
    return "crux_shields";                             \
  case PermissionName::CRUX_REFERRERS:                 \
    return "crux_referrers";                           \
  case PermissionName::CRUX_COOKIES:                   \
    return "crux_cookies";                             \
  case PermissionName::CRUX_SPEEDREADER:               \
    return "crux_speedreader";                         \
    CRUX_WALLET_WEB_PRINTING_CASES                     \
  case PermissionName::CRUX_GOOGLE_SIGN_IN:            \
    return "crux_google_sign_in";                      \
  case PermissionName::CRUX_OPEN_AI_CHAT:              \
    return "crux_open_ai_chat";                        \
  case PermissionName::WEB_PRINTING

#include <third_party/blink/renderer/modules/permissions/permission_utils.cc>

#undef WEB_PRINTING
#undef CRUX_WALLET_WEB_PRINTING_CASES

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_UTIL_GET_PERMISSION_STRING \
  case PermissionType::CRUX_ETHEREUM:                     \
    return "CruxEthereum";                                \
  case PermissionType::CRUX_SOLANA:                       \
    return "CruxSolana";                                  \
  case PermissionType::CRUX_CARDANO:                      \
    return "CruxCardano";                                 \
  case PermissionType::CRUX_POLKADOT:                     \
    return "CruxPolkadot";
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_UTIL_GET_PERMISSION_STRING \
  case PermissionType::CRUX_ETHEREUM:                     \
  case PermissionType::CRUX_SOLANA:                       \
  case PermissionType::CRUX_CARDANO:                      \
  case PermissionType::CRUX_POLKADOT:                     \
    NOTREACHED();
#endif

#define PERMISSION_UTIL_GET_PERMISSION_STRING           \
  case PermissionType::CRUX_ADS:                       \
    return "CruxAds";                                  \
  case PermissionType::CRUX_TRACKERS:                  \
    return "CruxTrackers";                             \
  case PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES: \
    return "CruxHttpUpgradableResource";               \
  case PermissionType::CRUX_FINGERPRINTING_V2:         \
    return "CruxFingerprintingV2";                     \
  case PermissionType::CRUX_SHIELDS:                   \
    return "CruxShields";                              \
  case PermissionType::CRUX_REFERRERS:                 \
    return "CruxReferrers";                            \
  case PermissionType::CRUX_COOKIES:                   \
    return "CruxCookies";                              \
  case PermissionType::CRUX_SPEEDREADER:               \
    return "CruxSpeedreaders";                         \
  case PermissionType::CRUX_GOOGLE_SIGN_IN:            \
    return "CruxGoogleSignInPermission";               \
  case PermissionType::CRUX_OPEN_AI_CHAT:              \
    return "CruxOpenAIChatPermission";                 \
    CRUX_WALLET_PERMISSION_UTIL_GET_PERMISSION_STRING

#define CRUX_PERMISSION_UTIL_PERMISSION_TYPE_TO_PERMISSIONS_POLICY_FEATURE \
  case PermissionType::CRUX_ETHEREUM:                                      \
  case PermissionType::CRUX_SOLANA:                                        \
  case PermissionType::CRUX_CARDANO:                                       \
  case PermissionType::CRUX_POLKADOT:                                      \
  case PermissionType::CRUX_ADS:                                           \
  case PermissionType::CRUX_TRACKERS:                                      \
  case PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES:                     \
  case PermissionType::CRUX_FINGERPRINTING_V2:                             \
  case PermissionType::CRUX_SHIELDS:                                       \
  case PermissionType::CRUX_REFERRERS:                                     \
  case PermissionType::CRUX_COOKIES:                                       \
  case PermissionType::CRUX_SPEEDREADER:                                   \
  case PermissionType::CRUX_GOOGLE_SIGN_IN:                                \
  case PermissionType::CRUX_OPEN_AI_CHAT:                                  \
    return std::nullopt;

#if BUILDFLAG(ENABLE_CRUX_WALLET)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE \
  case PermissionName::CRUX_ETHEREUM:                             \
    return PermissionType::CRUX_ETHEREUM;                         \
  case PermissionName::CRUX_SOLANA:                               \
    return PermissionType::CRUX_SOLANA;                           \
  case PermissionName::CRUX_CARDANO:                              \
    return PermissionType::CRUX_CARDANO;                          \
  case PermissionName::CRUX_POLKADOT:                             \
    return PermissionType::CRUX_POLKADOT;
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE \
  case PermissionName::CRUX_ETHEREUM:                             \
  case PermissionName::CRUX_SOLANA:                               \
  case PermissionName::CRUX_CARDANO:                              \
  case PermissionName::CRUX_POLKADOT:                             \
    NOTREACHED();
#endif

#define CRUX_PERMISSION_UTIL_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE \
  CRUX_WALLET_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE                \
  case PermissionName::CRUX_ADS:                                           \
    return PermissionType::CRUX_ADS;                                       \
  case PermissionName::CRUX_TRACKERS:                                      \
    return PermissionType::CRUX_TRACKERS;                                  \
  case PermissionName::CRUX_HTTP_UPGRADABLE_RESOURCES:                     \
    return PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES;                 \
  case PermissionName::CRUX_FINGERPRINTING_V2:                             \
    return PermissionType::CRUX_FINGERPRINTING_V2;                         \
  case PermissionName::CRUX_SHIELDS:                                       \
    return PermissionType::CRUX_SHIELDS;                                   \
  case PermissionName::CRUX_REFERRERS:                                     \
    return PermissionType::CRUX_SHIELDS;                                   \
  case PermissionName::CRUX_COOKIES:                                       \
    return PermissionType::CRUX_COOKIES;                                   \
  case PermissionName::CRUX_SPEEDREADER:                                   \
    return PermissionType::CRUX_SPEEDREADER;                               \
  case PermissionName::CRUX_GOOGLE_SIGN_IN:                                \
    return PermissionType::CRUX_GOOGLE_SIGN_IN;                            \
  case PermissionName::CRUX_OPEN_AI_CHAT:                                  \
    return PermissionType::CRUX_OPEN_AI_CHAT;

#include <third_party/blink/common/permissions/permission_utils.cc>
#undef CRUX_PERMISSION_UTIL_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE
#undef CRUX_WALLET_PERMISSION_DESCRIPTOR_INFO_TO_PERMISSION_TYPE
#undef CRUX_PERMISSION_UTIL_PERMISSION_TYPE_TO_PERMISSIONS_POLICY_FEATURE
#undef PERMISSION_UTIL_GET_PERMISSION_STRING
#undef CRUX_WALLET_PERMISSION_UTIL_GET_PERMISSION_STRING

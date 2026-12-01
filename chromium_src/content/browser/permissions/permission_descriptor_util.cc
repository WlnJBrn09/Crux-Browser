/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "content/public/browser/permission_descriptor_util.h"

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_NUM_CASES                         \
  case blink::PermissionType::CRUX_ETHEREUM:          \
    return CreatePermissionDescriptor(                 \
        blink::mojom::PermissionName::CRUX_ETHEREUM); \
  case blink::PermissionType::CRUX_SOLANA:            \
    return CreatePermissionDescriptor(                 \
        blink::mojom::PermissionName::CRUX_SOLANA);   \
  case blink::PermissionType::CRUX_CARDANO:           \
    return CreatePermissionDescriptor(                 \
        blink::mojom::PermissionName::CRUX_CARDANO);  \
  case blink::PermissionType::CRUX_POLKADOT:          \
    return CreatePermissionDescriptor(                 \
        blink::mojom::PermissionName::CRUX_POLKADOT);
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_NUM_CASES                \
  case blink::PermissionType::CRUX_ETHEREUM: \
  case blink::PermissionType::CRUX_SOLANA:   \
  case blink::PermissionType::CRUX_CARDANO:  \
  case blink::PermissionType::CRUX_POLKADOT: \
    NOTREACHED();
#endif

#define NUM                                                                   \
  CRUX_ADS:                                                                  \
  return CreatePermissionDescriptor(blink::mojom::PermissionName::CRUX_ADS); \
  case blink::PermissionType::CRUX_TRACKERS:                                 \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_TRACKERS);                        \
  case blink::PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES:                \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_HTTP_UPGRADABLE_RESOURCES);       \
  case blink::PermissionType::CRUX_FINGERPRINTING_V2:                        \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_FINGERPRINTING_V2);               \
  case blink::PermissionType::CRUX_SHIELDS:                                  \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_SHIELDS);                         \
  case blink::PermissionType::CRUX_REFERRERS:                                \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_REFERRERS);                       \
  case blink::PermissionType::CRUX_COOKIES:                                  \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_COOKIES);                         \
  case blink::PermissionType::CRUX_SPEEDREADER:                              \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_SPEEDREADER);                     \
    CRUX_WALLET_NUM_CASES                                                    \
  case blink::PermissionType::CRUX_GOOGLE_SIGN_IN:                           \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_GOOGLE_SIGN_IN);                  \
  case blink::PermissionType::CRUX_OPEN_AI_CHAT:                             \
    return CreatePermissionDescriptor(                                        \
        blink::mojom::PermissionName::CRUX_OPEN_AI_CHAT);                    \
  case blink::PermissionType::NUM

#include <content/browser/permissions/permission_descriptor_util.cc>

#undef NUM
#undef CRUX_WALLET_NUM_CASES

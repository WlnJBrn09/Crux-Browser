/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "components/permissions/permission_util.h"

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "components/permissions/permission_uma_util.h"
#include "content/public/browser/render_process_host.h"
#include "content/public/browser/storage_partition.h"
#include "third_party/blink/public/common/permissions/permission_utils.h"

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/content/browser/storage_partition_utils.h"
#include "crux/components/containers/core/common/features.h"
#endif

#define PermissionUtil PermissionUtil_ChromiumImpl

// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_UMA_CASES      \
  case RequestType::kCruxEthereum: \
  case RequestType::kCruxSolana:   \
  case RequestType::kCruxCardano:  \
  case RequestType::kCruxPolkadot:

// Since we don't do UMA just reuse an existing UMA type instead of adding one.
#define CRUX_GET_UMA_VALUE_FOR_REQUEST_TYPE      \
  case RequestType::kWidevine:                    \
    CRUX_WALLET_UMA_CASES                        \
  case RequestType::kCruxGoogleSignInPermission: \
  case RequestType::kCruxOnDeviceSpeechModel:    \
  case RequestType::kCruxOpenAIChat:             \
    return RequestTypeForUma::PERMISSION_VR;

// These requests may be batched together, so we must handle them explicitly as
// GetUmaValueForMultipleRequests expects only a few specific request types to
// be batched.
#define CRUX_GET_UMA_VALUE_FOR_REQUESTS              \
  if (first_request >= RequestType::kCruxMinValue && \
      first_request <= RequestType::kCruxMaxValue) { \
    return GetUmaValueForRequestType(first_request);  \
  }

#if BUILDFLAG(ENABLE_CRUX_WALLET)
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_TYPE_CASES      \
  case PermissionType::CRUX_ETHEREUM:          \
    return ContentSettingsType::CRUX_ETHEREUM; \
  case PermissionType::CRUX_SOLANA:            \
    return ContentSettingsType::CRUX_SOLANA;   \
  case PermissionType::CRUX_CARDANO:           \
    return ContentSettingsType::CRUX_CARDANO;  \
  case PermissionType::CRUX_POLKADOT:          \
    return ContentSettingsType::CRUX_POLKADOT;
#else
// CHROMIUM_SRC_INTERNAL_USE
#define CRUX_WALLET_PERMISSION_TYPE_CASES \
  case PermissionType::CRUX_ETHEREUM:     \
  case PermissionType::CRUX_SOLANA:       \
  case PermissionType::CRUX_CARDANO:      \
  case PermissionType::CRUX_POLKADOT:     \
    break;
#endif

#define PERMISSION_UTIL_PERMISSION_TYPE_TO_CONTENT_SETTINGS_TYPE \
  case PermissionType::CRUX_ADS:                                \
    return ContentSettingsType::CRUX_ADS;                       \
  case PermissionType::CRUX_TRACKERS:                           \
    return ContentSettingsType::CRUX_TRACKERS;                  \
  case PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES:          \
    return ContentSettingsType::CRUX_HTTP_UPGRADABLE_RESOURCES; \
  case PermissionType::CRUX_FINGERPRINTING_V2:                  \
    return ContentSettingsType::CRUX_FINGERPRINTING_V2;         \
  case PermissionType::CRUX_SHIELDS:                            \
    return ContentSettingsType::CRUX_SHIELDS;                   \
  case PermissionType::CRUX_REFERRERS:                          \
    return ContentSettingsType::CRUX_REFERRERS;                 \
  case PermissionType::CRUX_COOKIES:                            \
    return ContentSettingsType::CRUX_COOKIES;                   \
  case PermissionType::CRUX_SPEEDREADER:                        \
    return ContentSettingsType::CRUX_SPEEDREADER;               \
  case PermissionType::CRUX_GOOGLE_SIGN_IN:                     \
    return ContentSettingsType::CRUX_GOOGLE_SIGN_IN;            \
  case PermissionType::CRUX_OPEN_AI_CHAT:                       \
    return ContentSettingsType::CRUX_OPEN_AI_CHAT;              \
    CRUX_WALLET_PERMISSION_TYPE_CASES

#include <components/permissions/permission_util.cc>
#undef PermissionUtil
#undef CRUX_GET_UMA_VALUE_FOR_REQUEST_TYPE
#undef CRUX_WALLET_UMA_CASES
#undef CRUX_GET_UMA_VALUE_FOR_REQUESTS
#undef PERMISSION_UTIL_PERMISSION_TYPE_TO_CONTENT_SETTINGS_TYPE
#undef CRUX_WALLET_PERMISSION_TYPE_CASES

namespace permissions {

// static
std::string PermissionUtil::GetPermissionString(
    ContentSettingsType content_type) {
  switch (content_type) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case ContentSettingsType::CRUX_ETHEREUM:
      return "CruxEthereum";
    case ContentSettingsType::CRUX_SOLANA:
      return "CruxSolana";
    case ContentSettingsType::CRUX_CARDANO:
      return "CruxCardano";
    case ContentSettingsType::CRUX_POLKADOT:
      return "CruxPolkadot";
#endif
    case ContentSettingsType::CRUX_GOOGLE_SIGN_IN:
      return "CruxGoogleSignInPermission";
    case ContentSettingsType::CRUX_OPEN_AI_CHAT:
      return "CruxOpenAIChatPermission";
    default:
      return PermissionUtil_ChromiumImpl::GetPermissionString(content_type);
  }
}

// static
bool PermissionUtil::GetPermissionType(ContentSettingsType type,
                                       blink::PermissionType* out) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (type == ContentSettingsType::CRUX_ETHEREUM ||
      type == ContentSettingsType::CRUX_SOLANA ||
      type == ContentSettingsType::CRUX_CARDANO ||
      type == ContentSettingsType::CRUX_POLKADOT) {
    *out = PermissionType::WINDOW_MANAGEMENT;
    return true;
  }
#endif
  if (type == ContentSettingsType::CRUX_GOOGLE_SIGN_IN) {
    *out = PermissionType::CRUX_GOOGLE_SIGN_IN;
    return true;
  }
  if (type == ContentSettingsType::CRUX_OPEN_AI_CHAT) {
    *out = PermissionType::CRUX_OPEN_AI_CHAT;
    return true;
  }

  return PermissionUtil_ChromiumImpl::GetPermissionType(type, out);
}

// static
bool PermissionUtil::IsPermission(ContentSettingsType type) {
  switch (type) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case ContentSettingsType::CRUX_ETHEREUM:
    case ContentSettingsType::CRUX_SOLANA:
    case ContentSettingsType::CRUX_CARDANO:
    case ContentSettingsType::CRUX_POLKADOT:
      return true;
#endif
    case ContentSettingsType::CRUX_GOOGLE_SIGN_IN:
    case ContentSettingsType::CRUX_OPEN_AI_CHAT:
      return true;
    default:
      return PermissionUtil_ChromiumImpl::IsPermission(type);
  }
}

PermissionType PermissionUtil::ContentSettingsTypeToPermissionType(
    ContentSettingsType permission) {
  switch (permission) {
    case ContentSettingsType::CRUX_ADS:
      return PermissionType::CRUX_ADS;
    case ContentSettingsType::CRUX_TRACKERS:
      return PermissionType::CRUX_TRACKERS;
    case ContentSettingsType::CRUX_HTTP_UPGRADABLE_RESOURCES:
      return PermissionType::CRUX_HTTP_UPGRADABLE_RESOURCES;
    case ContentSettingsType::CRUX_FINGERPRINTING_V2:
      return PermissionType::CRUX_FINGERPRINTING_V2;
    case ContentSettingsType::CRUX_SHIELDS:
      return PermissionType::CRUX_SHIELDS;
    case ContentSettingsType::CRUX_REFERRERS:
      return PermissionType::CRUX_REFERRERS;
    case ContentSettingsType::CRUX_COOKIES:
      return PermissionType::CRUX_COOKIES;
    case ContentSettingsType::CRUX_SPEEDREADER:
      return PermissionType::CRUX_SPEEDREADER;
#if BUILDFLAG(ENABLE_CRUX_WALLET)
    case ContentSettingsType::CRUX_ETHEREUM:
      return PermissionType::CRUX_ETHEREUM;
    case ContentSettingsType::CRUX_SOLANA:
      return PermissionType::CRUX_SOLANA;
    case ContentSettingsType::CRUX_CARDANO:
      return PermissionType::CRUX_CARDANO;
    case ContentSettingsType::CRUX_POLKADOT:
      return PermissionType::CRUX_POLKADOT;
#endif
    case ContentSettingsType::CRUX_GOOGLE_SIGN_IN:
      return PermissionType::CRUX_GOOGLE_SIGN_IN;
    case ContentSettingsType::CRUX_OPEN_AI_CHAT:
      return PermissionType::CRUX_OPEN_AI_CHAT;
    default:
      return PermissionUtil_ChromiumImpl::ContentSettingsTypeToPermissionType(
          permission);
  }
}

GURL PermissionUtil::GetCanonicalOrigin(ContentSettingsType permission,
                                        const GURL& requesting_origin,
                                        const GURL& embedding_origin) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Use requesting_origin which will have the account identifier info.
  if (permission == ContentSettingsType::CRUX_ETHEREUM ||
      permission == ContentSettingsType::CRUX_SOLANA ||
      permission == ContentSettingsType::CRUX_CARDANO ||
      permission == ContentSettingsType::CRUX_POLKADOT) {
    return requesting_origin;
  }
#endif

  return PermissionUtil_ChromiumImpl::GetCanonicalOrigin(
      permission, requesting_origin, embedding_origin);
}

// static
bool PermissionUtil::IsPermissionBlockedInPartition(
    ContentSettingsType permission,
    const GURL& requesting_origin,
    content::RenderProcessHost* render_process_host) {
#if BUILDFLAG(ENABLE_CONTAINERS)
  if (base::FeatureList::IsEnabled(containers::features::kContainers)) {
    const auto& config =
        render_process_host->GetStoragePartition()->GetConfig();
    if (containers::IsContainersStoragePartition(config)) {
      return false;
    }
  }
#endif
  return PermissionUtil_ChromiumImpl::IsPermissionBlockedInPartition(
      permission, requesting_origin, render_process_host);
}

}  // namespace permissions

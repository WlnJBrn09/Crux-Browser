/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_DIAGNOSTIC_ENTRY_TYPES_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_DIAGNOSTIC_ENTRY_TYPES_H_

namespace crux_ads {

// Diagnostic entries should be visually sorted based on the enum order.
enum class DiagnosticEntryType {
  kDeviceId,
  kNotificationAdsEnabled,
  kSponsoredAdsEnabled,
  kNewTabPageAdsShown,
  kLanguage,
  kCountry,
  kSubdivisionCode,
  kSchemaVersion,
  kLastDatabaseMigrationFailureReason,
  kWalletValid,
  kWalletConnected,
  kIssuersValid,
  kConfirmationTokensRemaining,
  kCatalogId,
  kCatalogVersion,
  kCatalogLastUpdated,
  kLastUnIdleTime,
  kNewTabPageAdsSchemaVersion,
  kCatalogNextUpdate,
  kCatalogPermission,
  kNetworkConnectionPermission,
  kBrowserIsActivePermission,
  kFullScreenModePermission,
  kMediaPermission,
  kDoNotDisturbPermission,
  kIssuersPermission,
  kConfirmationTokensPermission,
  kUserActivityPermission,
  kCommandLinePermission,
  kCanShowNotificationsPermission,
  kTextClassificationResource,
  kPurchaseIntentResource,
  kAntiTargetingResource
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_DIAGNOSTICS_DIAGNOSTIC_ENTRY_TYPES_H_

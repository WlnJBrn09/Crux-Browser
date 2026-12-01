/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/sync/prefs/chrome_syncable_prefs_database.h"

#include <string_view>

#include "base/containers/fixed_flat_map.h"

namespace {
namespace crux_syncable_prefs_ids {
enum {
  // Starts at 300000 to avoid clashing with the Chromium's syncable_prefs_ids:
  // chrome_syncable_prefs_database.cc starts at 100000
  // ios_chrome_syncable_prefs_database.cc starts at 200000
  kProfileContentSettingsExceptionsShieldsAds = 300000,
  kProfileContentSettingsExceptionsTrackers = 300001,
  kProfileContentSettingsExceptionsHttpsUpgrades = 300002,
  kProfileContentSettingsExceptionsHttpUpgradableResources = 300003,
  kProfileContentSettingsExceptionsReferrers = 300004,
  kProfileContentSettingsExceptionsShieldsCookiesV3 = 300005,
  kProfileContentSettingsExceptionsCosmeticFiltering = 300006,
  kProfileContentSettingsExceptionsFingerprintingV2 = 300007,
  kProfileContentSettingsExceptionsCruxShields = 300008,
  kProfileContentSettingsExceptionsCruxSpeedreader = 300009,
  kProfileDefaultContentSettingValuesShieldsAds = 300010,
  kProfileDefaultContentSettingValuesTrackers = 300011,
  kProfileDefaultContentSettingValuesHttpsUpgrades = 300012,
  kProfileDefaultContentSettingValuesHttpUpgradableResources = 300013,
  kProfileDefaultContentSettingValuesReferrers = 300014,
  kProfileDefaultContentSettingValuesShieldsCookiesV3 = 300015,
  kProfileDefaultContentSettingValuesCosmeticFiltering = 300016,
  kProfileDefaultContentSettingValuesFingerprintingV2 = 300017,
  kProfileDefaultContentSettingValuesCruxShields = 300018,
  kProfileDefaultContentSettingValuesCruxSpeedreader = 300019,
  kProfileContentSettingsPartitionedExceptionsShieldsAds = 300020,
  kProfileContentSettingsPartitionedExceptionsTrackers = 300021,
  kProfileContentSettingsPartitionedExceptionsHttpsUpgrades = 300022,
  kProfileContentSettingsPartitionedExceptionsHttpUpgradableResources = 300023,
  kProfileContentSettingsPartitionedExceptionsReferrers = 300024,
  kProfileContentSettingsPartitionedExceptionsShieldsCookiesV3 = 300025,
  kProfileContentSettingsPartitionedExceptionsCosmeticFiltering = 300026,
  kProfileContentSettingsPartitionedExceptionsFingerprintingV2 = 300027,
  kProfileContentSettingsPartitionedExceptionsCruxShields = 300028,
  kProfileContentSettingsPartitionedExceptionsCruxSpeedreader = 300029,
};
}  // namespace crux_syncable_prefs_ids

const auto& CruxSyncablePreferences() {
  static constexpr auto kCruxSyncablePrefsAllowList = base::MakeFixedFlatMap<
      std::string_view, sync_preferences::SyncablePrefMetadata>({
      {"profile.content_settings.exceptions.cruxShields",
       {crux_syncable_prefs_ids::kProfileContentSettingsExceptionsCruxShields,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.cruxSpeedreader",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsCruxSpeedreader,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.cosmeticFilteringV2",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsCosmeticFiltering,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.fingerprintingV2",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsFingerprintingV2,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.httpUpgradableResources",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsHttpUpgradableResources,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.httpsUpgrades",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsHttpsUpgrades,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.referrers",
       {crux_syncable_prefs_ids::kProfileContentSettingsExceptionsReferrers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.shieldsAds",
       {crux_syncable_prefs_ids::kProfileContentSettingsExceptionsShieldsAds,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.shieldsCookiesV3",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsExceptionsShieldsCookiesV3,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.exceptions.trackers",
       {crux_syncable_prefs_ids::kProfileContentSettingsExceptionsTrackers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.cruxShields",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesCruxShields,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.cruxSpeedreader",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesCruxSpeedreader,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.cosmeticFilteringV2",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesCosmeticFiltering,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.fingerprintingV2",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesFingerprintingV2,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.httpUpgradableResources",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesHttpUpgradableResources,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.httpsUpgrades",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesHttpsUpgrades,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.referrers",
       {crux_syncable_prefs_ids::kProfileDefaultContentSettingValuesReferrers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.shieldsAds",
       {crux_syncable_prefs_ids::kProfileDefaultContentSettingValuesShieldsAds,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.shieldsCookiesV3",
       {crux_syncable_prefs_ids::
            kProfileDefaultContentSettingValuesShieldsCookiesV3,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.default_content_setting_values.trackers",
       {crux_syncable_prefs_ids::kProfileDefaultContentSettingValuesTrackers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kNone,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.cruxShields",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsCruxShields,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.cruxSpeedreader",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsCruxSpeedreader,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.cosmeticFilteringV2",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsCosmeticFiltering,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.fingerprintingV2",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsFingerprintingV2,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions."
       "httpUpgradableResources",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsHttpUpgradableResources,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.httpsUpgrades",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsHttpsUpgrades,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.referrers",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsReferrers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.shieldsAds",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsShieldsAds,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.shieldsCookiesV3",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsShieldsCookiesV3,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
      {"profile.content_settings.partitioned_exceptions.trackers",
       {crux_syncable_prefs_ids::
            kProfileContentSettingsPartitionedExceptionsTrackers,
        syncer::PREFERENCES, sync_preferences::PrefSensitivity::kNone,
        sync_preferences::MergeBehavior::kMergeableDict,
        sync_preferences::WriteBehavior::kWriteToBoth}},
  });
  return kCruxSyncablePrefsAllowList;
}
}  // namespace

#define GetSyncablePrefMetadata GetSyncablePrefMetadata_ChromiumImpl
#include <chrome/browser/sync/prefs/chrome_syncable_prefs_database.cc>
#undef GetSyncablePrefMetadata

const sync_preferences::SyncablePrefMetadata*
ChromeSyncablePrefsDatabase::GetSyncablePrefMetadata(
    std::string_view pref_name) const {
  const auto it = CruxSyncablePreferences().find(pref_name);
  if (it != CruxSyncablePreferences().end()) {
    return &it->second;
  }
  return GetSyncablePrefMetadata_ChromiumImpl(pref_name);
}

// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_PREF_NAMES_H_

namespace crux_shields {
namespace prefs {

inline constexpr char kAdBlockCheckedDefaultRegion[] =
    "crux.ad_block.checked_default_region";
inline constexpr char kAdBlockCheckedAllDefaultRegions[] =
    "crux.ad_block.checked_all_default_regions";
inline constexpr char kAdBlockCookieListOptInShown[] =
    "crux.ad_block.cookie_list_opt_in_shown";
inline constexpr char kAdBlockCookieListSettingTouched[] =
    "crux.ad_block.cookie_list_setting_touched";
inline constexpr char kAdBlockMobileNotificationsListSettingTouched[] =
    "crux.ad_block.mobile_notifications_list_setting_touched";

inline constexpr char kAdBlockCustomFilters[] = "crux.ad_block.custom_filters";
inline constexpr char kAdBlockRegionalFilters[] =
    "crux.ad_block.regional_filters";
inline constexpr char kAdBlockListSubscriptions[] =
    "crux.ad_block.list_subscriptions";
inline constexpr char kAdBlockDebugMode[] = "crux.ad_block.debug_mode";
inline constexpr char kAdBlockDeveloperMode[] = "crux.ad_block.developer_mode";

inline constexpr char kMigratedAdblockSocialMediaBlockingSettings[] =
    "crux.migrated_adblock_social_media_blocking_settings";
inline constexpr char kFBEmbedControlType[] = "crux.shields.fb_embed_default";
inline constexpr char kTwitterEmbedControlType[] =
    "crux.shields.twitter_embed_default";
inline constexpr char kLinkedInEmbedControlType[] =
    "crux.shields.linkedin_embed_default";

inline constexpr char kReduceLanguageEnabled[] = "crux.reduce_language";
inline constexpr char kHttpsUpgradeSettingsMigrated[] =
    "crux.https_upgrade_settings_migrated";

inline constexpr char kAdBlockOnlyModeEnabled[] =
    "crux.shields.adblock_only_mode_enabled";
inline constexpr char kAdBlockOnlyModeWasEnabledForSupportedLocale[] =
    "crux.shields.adblock_only_mode_was_enabled_for_supported_locale";
inline constexpr char kShieldsDisabledCount[] = "crux.shields.disabled_count";
inline constexpr char kAdBlockOnlyModePromptDismissed[] =
    "crux.shields.adblock_only_mode_prompt_dismissed";
inline constexpr char kAllowElementBlockerInPrivateMode[] =
    "crux.allow_element_blocker_in_private_mode";
inline constexpr char kShredBrowsingHistoryEnabled[] =
    "crux.shields.shred_browsing_history";

inline constexpr char kAdsBlocked[] = "crux.stats.ads_blocked";
// We no longer update this pref, but we keep it around for now because it's
// added to kAdsBlocked when being displayed.
inline constexpr char kTrackersBlocked[] = "crux.stats.trackers_blocked";
inline constexpr char kJavascriptBlocked[] = "crux.stats.javascript_blocked";
inline constexpr char kHttpsUpgradesStat[] = "crux.stats.https_upgrades";
inline constexpr char kFingerprintingBlocked[] =
    "crux.stats.fingerprinting_blocked";

}  // namespace prefs
}  // namespace crux_shields

#endif  // CRUX_COMPONENTS_CRUX_SHIELDS_CORE_COMMON_PREF_NAMES_H_

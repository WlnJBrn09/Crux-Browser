/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CONSTANTS_PREF_NAMES_H_
#define CRUX_COMPONENTS_CONSTANTS_PREF_NAMES_H_

#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "build/build_config.h"

inline constexpr char kCruxAutofillPrivateWindows[] =
    "crux.autofill_private_windows";
inline constexpr char kCruxPasswordManagerFillEnabled[] =
    "crux.password_manager.fill_enabled";
inline constexpr char kManagedCruxShieldsDisabledForUrls[] =
    "crux.managed_shields_disabled";
inline constexpr char kManagedCruxShieldsEnabledForUrls[] =
    "crux.managed_shields_enabled";
inline constexpr char kManagedDefaultCruxFingerprintingV2[] =
    "crux.profile.managed_default_content_settings.crux_fingerprinting_v2";
inline constexpr char kLastCheckYMD[] = "crux.stats.last_check_ymd";
inline constexpr char kLastCheckWOY[] = "crux.stats.last_check_woy";
inline constexpr char kLastCheckMonth[] = "crux.stats.last_check_month";
inline constexpr char kFirstCheckMade[] = "crux.stats.first_check_made";
// Set to true if the user met the threshold requirements and successfully
// sent a ping to the stats-updater server.
inline constexpr char kThresholdCheckMade[] =
    "crux.stats.threshold_check_made";
// Anonymous usage pings enabled
inline constexpr char kStatsReportingEnabled[] =
    "crux.stats.reporting_enabled";
// Serialized query for to send to the stats-updater server. Needs to be saved
// in the case that the user sends the standard usage ping, stops the browser,
// meets the threshold requirements, and then starts the browser before the
// threshold ping was sent.
inline constexpr char kThresholdQuery[] = "crux.stats.threshold_query";
inline constexpr char kWeekOfInstallation[] =
    "crux.stats.week_of_installation";
inline constexpr char kWidevineEnabled[] = "crux.widevine_opted_in";
inline constexpr char kAskEnableWidvine[] = "crux.ask_widevine_install";
inline constexpr char kShowBookmarksButton[] = "crux.show_bookmarks_button";
inline constexpr char kShowBookmarkBarInstructions[] =
    "crux.show_bookmark_bar_instructions";
inline constexpr char kLocalAutofillDetails[] = "crux.autofill.encrypted_details";
inline constexpr char kShowSidePanelButton[] = "crux.show_side_panel_button";
inline constexpr char kShowScreenshotButton[] = "crux.show_screenshot_button";
inline constexpr char kLocationBarIsWide[] = "crux.location_bar_is_wide";
inline constexpr char kReferralDownloadID[] = "crux.referral.download_id";
inline constexpr char kReferralTimestamp[] = "crux.referral.timestamp";
inline constexpr char kReferralAttemptTimestamp[] =
    "crux.referral.referral_attempt_timestamp";
inline constexpr char kReferralAttemptCount[] =
    "crux.referral.referral_attempt_count";
inline constexpr char kReferralAndroidFirstRunTimestamp[] =
    "crux.referral_android_first_run_timestamp";
inline constexpr char kNoScriptControlType[] = "crux.no_script_default";
inline constexpr char kShieldsAdvancedViewEnabled[] =
    "crux.shields.advanced_view_enabled";
inline constexpr char kShieldsStatsBadgeVisible[] =
    "crux.shields.stats_badge_visible";
inline constexpr char kAdControlType[] = "crux.ad_default";
inline constexpr char kGoogleLoginControlType[] = "crux.google_login_default";
// Deprecated
inline constexpr char kWebTorrentEnabled[] = "crux.webtorrent_enabled";
inline constexpr char kHangoutsEnabled[] = "crux.hangouts_enabled";
inline constexpr char kNewTabPageShowClock[] = "crux.new_tab_page.show_clock";
inline constexpr char kNewTabPageClockFormat[] =
    "crux.new_tab_page.clock_format";
inline constexpr char kNewTabPageShowStats[] = "crux.new_tab_page.show_stats";
inline constexpr char kNewTabPageShowRewards[] =
    "crux.new_tab_page.show_rewards";
inline constexpr char kNewTabPageShowCruxVPN[] =
    "crux.new_tab_page.show_crux_vpn";
inline constexpr char kNewTabPageHideAllWidgets[] =
    "crux.new_tab_page.hide_all_widgets";
inline constexpr char kNewTabPageShowsOptions[] =
    "crux.new_tab_page.shows_options";
inline constexpr char kCruxDarkMode[] = "crux.dark_mode";
inline constexpr char kCruxShieldsSettingsVersion[] =
    "crux.shields_settings_version";
inline constexpr char kDefaultBrowserPromptEnabled[] =
    "crux.default_browser_prompt_enabled";

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
inline constexpr char kWebDiscoveryEnabled[] = "crux.web_discovery_enabled";
inline constexpr char kWebDiscoveryCTAState[] = "crux.web_discovery.cta_state";
#endif
inline constexpr char kCruxSearchVisitCount[] =
    "crux.crux_search_visit_count";

inline constexpr char kCruxGCMChannelStatus[] = "crux.gcm.channel_status";
inline constexpr char kImportDialogExtensions[] = "import_dialog_extensions";
inline constexpr char kImportDialogPayments[] = "import_dialog_payments";
// Deprecated: migrated into the upstream prefs::kCtrlTabMru.
inline constexpr char kMRUCyclingEnabled[] = "crux.mru_cycling_enabled";
inline constexpr char kTabsSearchShow[] = "crux.tabs_search_show";
inline constexpr char kTabMuteIndicatorNotClickable[] =
    "crux.tabs.mute_indicator_not_clickable";
inline constexpr char kDontAskForCrashReporting[] =
    "crux.dont_ask_for_crash_reporting";

// Cast extension requires a browser restart once the setting is toggled.
// kEnableMediaRouterOnRestart is used as a proxy to identify the current
// state of the switch and prefs::kEnableMediaRouter is updated to
// kEnableMediaRouterOnRestart on restart.
inline constexpr char kEnableMediaRouterOnRestart[] =
    "crux.enable_media_router_on_restart";

#if BUILDFLAG(IS_ANDROID)
inline constexpr char kDesktopModeEnabled[] = "crux.desktop_mode_enabled";
inline constexpr char kPlayYTVideoInBrowserEnabled[] =
    "crux.play_yt_video_in_browser_enabled";
inline constexpr char kBackgroundVideoPlaybackEnabled[] =
    "crux.background_video_playback";
inline constexpr char kSafetynetCheckFailed[] = "safetynetcheck.failed";
inline constexpr char kSafetynetStatus[] = "safetynet.status";
// Google Ads click id from the Play Store install referrer.
inline constexpr char kReferralAndroidGbraid[] =
    "crux.referral.android_gbraid";
#endif

#if !BUILDFLAG(IS_ANDROID)
inline constexpr char kEnableWindowClosingConfirm[] =
    "crux.enable_window_closing_confirm";
inline constexpr char kShowFullscreenReminder[] =
    "crux.show_fullscreen_reminder";
#endif

inline constexpr char kDefaultBrowserLaunchingCount[] =
    "crux.default_browser.launching_count";

// Whether the bookmark bar default (shown) has been applied to a profile
// made when it was hidden by default.
inline constexpr char kBookmarkBarShownByDefaultMigrated[] =
    "crux.bookmarks.bar_shown_by_default_migrated";

// deprecated
inline constexpr char kOtherBookmarksMigrated[] =
    "crux.other_bookmarks_migrated";

// Obsolete widget removal prefs
#if !BUILDFLAG(IS_IOS) && !BUILDFLAG(IS_ANDROID)
inline constexpr char kFTXAccessToken[] = "crux.ftx.access_token";
inline constexpr char kFTXOauthHost[] = "crux.ftx.oauth_host";
inline constexpr char kFTXNewTabPageShowFTX[] = "ftx.new_tab_page.show_ftx";
inline constexpr char kCryptoDotComNewTabPageShowCryptoDotCom[] =
    "crypto_dot_com.new_tab_page.show_crypto_dot_com";
inline constexpr char kCryptoDotComHasBoughtCrypto[] =
    "crypto_dot_com.new_tab_page.has_bought_crypto";
inline constexpr char kCryptoDotComHasInteracted[] =
    "crypto_dot_com.new_tab_page.has_interacted";
inline constexpr char kGeminiAccessToken[] = "crux.gemini.access_token";
inline constexpr char kGeminiRefreshToken[] = "crux.gemini.refresh_token";
inline constexpr char kNewTabPageShowGemini[] =
    "crux.new_tab_page.show_gemini";
#endif

#if !BUILDFLAG(IS_IOS)
inline constexpr char kBinanceAccessToken[] = "crux.binance.access_token";
inline constexpr char kBinanceRefreshToken[] = "crux.binance.refresh_token";
inline constexpr char kNewTabPageShowBinance[] =
    "crux.new_tab_page.show_binance";
inline constexpr char kCruxSuggestedSiteSuggestionsEnabled[] =
    "crux.crux_suggested_site_suggestions_enabled";
#endif

#endif  // CRUX_COMPONENTS_CONSTANTS_PREF_NAMES_H_

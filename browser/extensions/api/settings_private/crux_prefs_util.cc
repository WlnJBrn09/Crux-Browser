/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/api/settings_private/crux_prefs_util.h"

#include "crux/browser/ui/crux_mouse/crux_mouse_prefs.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/common/pref_names.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/de_amp/common/pref_names.h"
#include "crux/components/debounce/core/common/pref_names.h"
#include "crux/components/decentralized_dns/core/pref_names.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/local_ai/buildflags/buildflags.h"
#include "crux/components/ntp_background_images/common/pref_names.h"
#include "crux/components/omnibox/browser/crux_omnibox_prefs.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/request_otr/common/pref_names.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/traffic_control/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "crux/components/webcompat_reporter/common/pref_names.h"
#include "chrome/browser/extensions/api/settings_private/prefs_util.h"
#include "chrome/common/extensions/api/settings_private.h"
#include "chrome/common/pref_names.h"
#include "components/bookmarks/common/bookmark_pref_names.h"
#include "components/browsing_data/core/pref_names.h"
#include "components/gcm_driver/gcm_buildflags.h"
#include "components/history/core/common/pref_names.h"
#include "components/omnibox/browser/omnibox_prefs.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/core/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_LOCAL_AI)
#include "crux/components/local_ai/core/pref_names.h"
#endif

#if defined(TOOLKIT_VIEWS)
#include "crux/components/sidebar/browser/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/speedreader_pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/core/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/browser/pref_names.h"
#endif

#if BUILDFLAG(IS_WIN)
#include "crux/components/windows_recall/windows_recall.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#include "crux/components/traffic_control/core/browser/pref_names.h"
#endif

namespace extensions {

using ntp_background_images::prefs::kNewTabPageShowBackgroundImage;

namespace settings_api = api::settings_private;

const PrefsUtil::TypedPrefMap& CruxPrefsUtil::GetAllowlistedKeys() {
  // Static cache, similar to parent class
  static PrefsUtil::TypedPrefMap* s_crux_allowlist = nullptr;
  if (s_crux_allowlist) {
    return *s_crux_allowlist;
  }
  s_crux_allowlist = new PrefsUtil::TypedPrefMap();
  // Start with parent class allowlist
  const auto chromium_prefs = PrefsUtil::GetAllowlistedKeys();
  s_crux_allowlist->insert(chromium_prefs.begin(), chromium_prefs.end());
  // Add Crux values to the allowlist
  // import data
  (*s_crux_allowlist)[kImportDialogExtensions] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kImportDialogPayments] =
      settings_api::PrefType::kBoolean;
  // Default Crux shields
  (*s_crux_allowlist)[kShieldsAdvancedViewEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kShieldsStatsBadgeVisible] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kAdControlType] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kGoogleLoginControlType] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kFBEmbedControlType] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kTwitterEmbedControlType] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kLinkedInEmbedControlType] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kReduceLanguageEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kAdBlockDeveloperMode] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_shields::prefs::kAdBlockOnlyModeEnabled] =
      settings_api::PrefType::kBoolean;

  // Webcompat Reporter
  (*s_crux_allowlist)[webcompat_reporter::prefs::kContactInfoSaveFlagPrefs] =
      settings_api::PrefType::kBoolean;

  // Rewards/Ads prefs
  (*s_crux_allowlist)[crux_rewards::prefs::kEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_rewards::prefs::kShowLocationBarButton] =
      settings_api::PrefType::kBoolean;

  // autofill prefs
  (*s_crux_allowlist)[kCruxAutofillPrivateWindows] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kCruxPasswordManagerFillEnabled] =
      settings_api::PrefType::kBoolean;

  // appearance prefs
  (*s_crux_allowlist)[kShowBookmarksButton] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kShowSidePanelButton] = settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  (*s_crux_allowlist)[crux_news::prefs::kShouldShowToolbarButton] =
      settings_api::PrefType::kBoolean;
#endif
  (*s_crux_allowlist)[kLocationBarIsWide] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[omnibox::kAutocompleteEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[omnibox::kOnDeviceSuggestionsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[omnibox::kHistorySuggestionsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[omnibox::kBookmarkSuggestionsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[omnibox::kCommanderSuggestionsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kAskEnableWidvine] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kTabHoverMode] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_tabs::kTabMinWidthMode] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[kTabMuteIndicatorNotClickable] =
      settings_api::PrefType::kBoolean;
#if BUILDFLAG(IS_MAC)
  (*s_crux_allowlist)[prefs::kShowFullscreenToolbar] =
      settings_api::PrefType::kBoolean;
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN)
  (*s_crux_allowlist)[crux_vpn::prefs::kCruxVPNShowButton] =
      settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
  (*s_crux_allowlist)[crux_vpn::prefs::kCruxVPNWireguardEnabled] =
      settings_api::PrefType::kBoolean;
#endif
#endif
#if defined(TOOLKIT_VIEWS)
  (*s_crux_allowlist)[sidebar::kSidebarShowOption] =
      settings_api::PrefType::kNumber;
#endif
#if BUILDFLAG(ENABLE_SPEEDREADER)
  (*s_crux_allowlist)[speedreader::kSpeedreaderEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[speedreader::kSpeedreaderAllowedForAllReadableSites] =
      settings_api::PrefType::kBoolean;
#endif
  // De-AMP feature
  (*s_crux_allowlist)[de_amp::kDeAmpPrefEnabled] =
      settings_api::PrefType::kBoolean;
  // Debounce feature
  (*s_crux_allowlist)[debounce::prefs::kDebounceEnabled] =
      settings_api::PrefType::kBoolean;
  // new tab prefs
#if BUILDFLAG(ENABLE_CRUX_ADS)
  (*s_crux_allowlist)[crux_ads::prefs::kSponsoredEnabled] =
      settings_api::PrefType::kBoolean;
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  (*s_crux_allowlist)[kNewTabPageShowBackgroundImage] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kNewTabPageShowClock] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kNewTabPageShowStats] = settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kNewTabPageShowRewards] =
      settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_CRUX_TALK)
  (*s_crux_allowlist)[crux_talk::prefs::kNewTabPageShowCruxTalk] =
      settings_api::PrefType::kBoolean;
#endif
  (*s_crux_allowlist)[kNewTabPageShowCruxVPN] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kNewTabPageShowsOptions] =
      settings_api::PrefType::kNumber;
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  // Web discovery prefs
  (*s_crux_allowlist)[kWebDiscoveryEnabled] = settings_api::PrefType::kBoolean;
#endif
  // Clear browsing data on exit prefs.
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteBrowsingHistoryOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteDownloadHistoryOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteCacheOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteCookiesOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeletePasswordsOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteFormDataOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteSiteSettingsOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteHostedAppsDataOnExit] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteCruxLeoHistory] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[browsing_data::prefs::kDeleteCruxLeoHistoryOnExit] =
      settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  (*s_crux_allowlist)[kCruxWaybackMachineEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kCruxWaybackMachineAutoCheckEnabled] =
      settings_api::PrefType::kBoolean;
#endif
  (*s_crux_allowlist)[kEnableWindowClosingConfirm] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kEnableClosingLastTab] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kShowFullscreenReminder] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kWebViewRoundedCorners] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[kCruxSubtleAppMenuLogo] =
      settings_api::PrefType::kBoolean;

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Crux Wallet pref
  (*s_crux_allowlist)[crux_wallet::kCruxWalletSelectedNetworks] =
      settings_api::PrefType::kDictionary;
  (*s_crux_allowlist)[crux_wallet::kDefaultEthereumWallet] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_wallet::kDefaultSolanaWallet] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_wallet::kDefaultCardanoWallet] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_wallet::kDefaultBaseCurrency] =
      settings_api::PrefType::kString;
  (*s_crux_allowlist)[crux_wallet::kShowWalletIconOnToolbar] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_wallet::kCruxWalletAutoLockMinutes] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)
      [crux_wallet::kCruxWalletTransactionSimulationOptInStatus] =
          settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_wallet::kCruxWalletNftDiscoveryEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_wallet::kCruxWalletPrivateWindowsEnabled] =
      settings_api::PrefType::kBoolean;
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  // Leo Assistant pref
  (*s_crux_allowlist)[ai_chat::prefs::kCruxChatStorageEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxChatAutocompleteProviderEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatContextMenuEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatShowToolbarButton] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatTabOrganizationEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)
      [ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent] =
          settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_LOCAL_AI)
  // Owned by the chrome://history toggle; the Leo settings page reads it to
  // disable the send-page-content sub-option.
  (*s_crux_allowlist)[local_ai::prefs::kCruxHistoryEmbeddingsEnabled] =
      settings_api::PrefType::kBoolean;
#endif  // BUILDFLAG(ENABLE_LOCAL_AI)
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatTabOrganizationModelKey] =
      settings_api::PrefType::kString;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatUserCustomizationEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatUserMemoryEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[ai_chat::prefs::kCruxAIChatOllamaFetchEnabled] =
      settings_api::PrefType::kBoolean;

#if BUILDFLAG(ENABLE_LOCAL_AI)
  // On-device AI pref
  (*s_crux_allowlist)[local_ai::prefs::kCruxHistoryEmbeddingsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[local_ai::prefs::kOnDeviceSpeechEnglishModelEnabled] =
      settings_api::PrefType::kBoolean;
#endif

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
  // Push Messaging Pref
  (*s_crux_allowlist)[kCruxGCMChannelStatus] =
      settings_api::PrefType::kBoolean;
#endif
  // Omnibox pref
  (*s_crux_allowlist)[omnibox::kPreventUrlElisionsInOmnibox] =
      settings_api::PrefType::kBoolean;
#if BUILDFLAG(ENABLE_TOR)
  (*s_crux_allowlist)[tor::prefs::kBridgesConfig] =
      settings_api::PrefType::kDictionary;
#endif
  (*s_crux_allowlist)[prefs::kWebRTCIPHandlingPolicy] =
      settings_api::PrefType::kString;
  (*s_crux_allowlist)[prefs::kCruxHistoryRetentionDays] =
      settings_api::PrefType::kNumber;
  // Request OTR feature
  (*s_crux_allowlist)[request_otr::kRequestOTRActionOption] =
      settings_api::PrefType::kNumber;

  (*s_crux_allowlist)[decentralized_dns::kUnstoppableDomainsResolveMethod] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[decentralized_dns::kENSResolveMethod] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[decentralized_dns::kEnsOffchainResolveMethod] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[decentralized_dns::kSnsResolveMethod] =
      settings_api::PrefType::kNumber;

  // Media router pref
  (*s_crux_allowlist)[kEnableMediaRouterOnRestart] =
      settings_api::PrefType::kBoolean;

#if defined(TOOLKIT_VIEWS)
  // Crux tab modes & vertical tab strip prefs
  (*s_crux_allowlist)[crux_tabs::kCruxTabMode] =
      settings_api::PrefType::kNumber;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsCollapsed] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)["crux.focus_mode.enabled"] =
      settings_api::PrefType::kBoolean;
  // Crux Mouse.
  for (const char* pref :
       {crux_mouse::kEnabled, crux_mouse::kAccelerationEnabled,
        crux_mouse::kArrowAccelerationEnabled}) {
    (*s_crux_allowlist)[pref] = settings_api::PrefType::kBoolean;
  }
  for (const char* pref :
       {crux_mouse::kBaseSpeed, crux_mouse::kMaxSpeed,
        crux_mouse::kArrowBaseSpeed, crux_mouse::kArrowMaxSpeed}) {
    (*s_crux_allowlist)[pref] = settings_api::PrefType::kNumber;
  }
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsFloatingEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsShowTitleOnWindow] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsOnRight] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsShowScrollbar] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kShowHorizontalTabScrollButtons] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsExpandedStatePerWindow] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsHideCompletelyWhenCollapsed] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kVerticalTabsShowToggleButton] =
      settings_api::PrefType::kBoolean;

  // Horizontal tabs settings
  (*s_crux_allowlist)[crux_tabs::kCompactHorizontalTabs] =
      settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
  (*s_crux_allowlist)[playlist::kPlaylistEnabledPref] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[playlist::kPlaylistCacheByDefault] =
      settings_api::PrefType::kBoolean;
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

#if !BUILDFLAG(IS_ANDROID)
  (*s_crux_allowlist)[crux_tabs::kSharedPinnedTab] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kTreeTabsEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kAlwaysHideTabCloseButton] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kMiddleClickCloseTabEnabled] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kScrollableHorizontalTabStrip] =
      settings_api::PrefType::kBoolean;
  (*s_crux_allowlist)[crux_tabs::kAlwaysUseMiniAccentIcon] =
      settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(IS_WIN)
  (*s_crux_allowlist)[windows_recall::prefs::kWindowsRecallDisabled] =
      settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(ENABLE_PSST)
  (*s_crux_allowlist)[psst::prefs::kPsstEnabled] =
      settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  (*s_crux_allowlist)
      [email_aliases::prefs::kEmailAliasesNewAliasAutofillSuggestionEnabled] =
          settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
  (*s_crux_allowlist)[containers::prefs::kContainersEnabled] =
      settings_api::PrefType::kBoolean;
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  (*s_crux_allowlist)[traffic_control::prefs::kTrafficControlEnabled] =
      settings_api::PrefType::kBoolean;
#endif

  return *s_crux_allowlist;
}

}  // namespace extensions

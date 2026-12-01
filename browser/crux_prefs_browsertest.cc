/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/feature_list.h"
#include "crux/browser/metrics/buildflags/buildflags.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/global_privacy_control/pref_names.h"
#include "crux/components/ntp_background_images/buildflags/buildflags.h"
#include "crux/components/query_filter/common/pref_names.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/new_tab_page/prefs/ntp_pref_names.h"
#include "chrome/browser/prefetch/pref_names.h"
#include "chrome/browser/preloading/preloading_prefs.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/pref_names.h"
#include "chrome/test/base/chrome_test_utils.h"
#include "chrome/test/base/platform_browser_test.h"
#include "components/embedder_support/pref_names.h"
#include "components/gcm_driver/gcm_buildflags.h"
#include "components/ntp_tiles/tile_type.h"
#include "components/omnibox/browser/aim_eligibility_service.h"
#include "components/omnibox/browser/omnibox_prefs.h"
#include "components/policy/core/common/policy_pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/safe_browsing/core/common/safe_browsing_prefs.h"
#include "components/signin/public/base/signin_pref_names.h"
#include "components/spellcheck/browser/pref_names.h"
#include "components/sync/base/pref_names.h"
#include "content/public/test/browser_test.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/components/crux_wayback_machine/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/pref_names.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "chrome/browser/ui/webui/bookmarks/bookmark_prefs.h"
#include "chrome/browser/ui/webui/side_panel/bookmarks/bookmarks.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
#include "crux/browser/ntp_background/ntp_background_prefs.h"
#endif

using CruxProfilePrefsBrowserTest = PlatformBrowserTest;
using CruxLocalStatePrefsBrowserTest = PlatformBrowserTest;

// Check download prompt preference is set to true by default.
IN_PROC_BROWSER_TEST_F(CruxProfilePrefsBrowserTest, DownloadPromptDefault) {
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kPromptForDownload));
}

IN_PROC_BROWSER_TEST_F(CruxProfilePrefsBrowserTest, MiscCruxPrefs) {
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kShieldsAdvancedViewEnabled));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kShieldsStatsBadgeVisible));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kAdControlType));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kGoogleLoginControlType));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      query_filter::kTrackingQueryParametersFilteringEnabled));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      global_privacy_control::kGlobalPrivacyControlEnabled));
  EXPECT_EQ(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
                crux_shields::prefs::kReduceLanguageEnabled),
            base::FeatureList::IsEnabled(
                crux_shields::features::kCruxReduceLanguage));
  EXPECT_EQ(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
                kShowSidePanelButton),
            !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED));

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kCruxWaybackMachineEnabled));
#endif
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      crux_rewards::prefs::kShowLocationBarButton));
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  EXPECT_EQ(crux_wallet::GetDefaultEthereumWallet(
                chrome_test_utils::GetProfile(this)->GetPrefs()),
            crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);
  EXPECT_EQ(crux_wallet::GetDefaultSolanaWallet(
                chrome_test_utils::GetProfile(this)->GetPrefs()),
            crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension);
  EXPECT_EQ(crux_wallet::GetDefaultCardanoWallet(
                chrome_test_utils::GetProfile(this)->GetPrefs()),
            crux_wallet::mojom::DefaultWallet::CruxWallet);
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      crux_wallet::kShowWalletIconOnToolbar));
#endif
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kCtrlTabMru));
#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kCruxGCMChannelStatus));
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      crux_vpn::prefs::kCruxVPNShowButton));
#endif

#if BUILDFLAG(ENABLE_CUSTOM_BACKGROUND)
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->HasPrefPath(
      NTPBackgroundPrefs::kDeprecatedPrefName));
#endif

#if !BUILDFLAG(IS_ANDROID)
  EXPECT_EQ(static_cast<int>(side_panel::mojom::ViewType::kCompact),
            chrome_test_utils::GetProfile(this)->GetPrefs()->GetInteger(
                bookmarks_webui::prefs::kBookmarksViewType));
#endif
}

IN_PROC_BROWSER_TEST_F(CruxProfilePrefsBrowserTest,
                       DisableGoogleServicesByDefault) {
#if defined(TOOLKIT_VIEWS)
  constexpr char kSideSearchEnabled[] = "side_search.enabled";
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kSideSearchEnabled));
#endif
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      embedder_support::kAlternateErrorPagesEnabled));
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      spellcheck::prefs::kSpellCheckUseSpellingService));
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kSafeBrowsingExtendedReportingOptInAllowed));
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kSafeBrowsingDeepScanningEnabled));
#if !BUILDFLAG(IS_ANDROID)
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kSearchSuggestEnabled));
#endif
  EXPECT_EQ(chrome_test_utils::GetProfile(this)->GetPrefs()->GetInteger(
                prefetch::prefs::kNetworkPredictionOptions),
            static_cast<int>(prefetch::NetworkPredictionOptions::kDisabled));
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kSigninAllowedOnNextStartup));
#if !BUILDFLAG(IS_ANDROID)
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      ntp_prefs::kNtpCustomLinksVisible));
#endif
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      policy::policy_prefs::kHideWebStoreIcon));

  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kWebRtcEventLogCollectionAllowed));
  EXPECT_FALSE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      prefs::kWebRtcTextLogCollectionAllowed));
}

IN_PROC_BROWSER_TEST_F(CruxProfilePrefsBrowserTest, MediaRouterPrefTest) {
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      ::prefs::kEnableMediaRouter));
  EXPECT_TRUE(chrome_test_utils::GetProfile(this)->GetPrefs()->GetBoolean(
      kEnableMediaRouterOnRestart));
}

IN_PROC_BROWSER_TEST_F(CruxProfilePrefsBrowserTest, AIModePrefTest) {
  EXPECT_EQ(-1, chrome_test_utils::GetProfile(this)->GetPrefs()->GetInteger(
                    ::omnibox::kAIModeSettings));
  EXPECT_FALSE(AimEligibilityService::IsAimAllowedByPolicy(
      chrome_test_utils::GetProfile(this)->GetPrefs()));
}

IN_PROC_BROWSER_TEST_F(CruxLocalStatePrefsBrowserTest, DefaultLocalStateTest) {
#if BUILDFLAG(ENABLE_CRASH_DIALOG)
  EXPECT_FALSE(
      g_browser_process->local_state()->GetBoolean(kDontAskForCrashReporting));
#endif
}

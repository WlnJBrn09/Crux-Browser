// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_new_tab_page_refresh/new_tab_page_initializer.h"

#include <memory>
#include <utility>

#include "base/check.h"
#include "base/feature_list.h"
#include "base/strings/strcat.h"
#include "crux/browser/new_tab/new_tab_shows_options.h"
#include "crux/browser/ntp_background/crux_ntp_custom_background_service_factory.h"
#include "crux/browser/resources/crux_new_tab_page_refresh/grit/crux_new_tab_page_refresh_generated_map.h"
#include "crux/browser/ui/crux_ui_features.h"
#include "crux/browser/ui/webui/crux_sanitized_image_source.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_search_conversion/pref_names.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/ntp_background_images/browser/features.h"
#include "crux/components/ntp_background_images/browser/ntp_custom_images_source.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#include "chrome/browser/themes/theme_syncable_service.h"
#include "chrome/browser/ui/webui/favicon_source.h"
#include "chrome/browser/ui/webui/plural_string_handler.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "chrome/common/pref_names.h"
#include "chrome/common/webui_url_constants.h"
#include "components/favicon_base/favicon_url_parser.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_strings.h"
#include "components/grit/crux_components_webui_strings.h"
#include "components/ntp_tiles/constants.h"
#include "components/prefs/pref_service.h"
#include "components/regional_capabilities/regional_capabilities_country_id.h"
#include "components/regional_capabilities/regional_capabilities_service.h"
#include "components/strings/grit/components_strings.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/webui/web_ui_util.h"
#include "ui/webui/webui_util.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/browser/crux_stats/first_run_util.h"
#include "crux/components/ai_chat/core/browser/utils.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/features.h"
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_util.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/crux_talk/pref_names.h"
#endif

namespace crux_new_tab_page_refresh {

namespace {

using regional_capabilities::RegionalCapabilitiesServiceFactory;

constexpr char kCruxSearchHost[] = "search.brave.com";
constexpr char kYahooSearchHost[] = "search.yahoo.co.jp";

}  // namespace

std::string_view GetSearchDefaultHost(
    regional_capabilities::RegionalCapabilitiesService* regional_capabilities) {
  CHECK(regional_capabilities);
  regional_capabilities::CountryIdHolder country_id =
      regional_capabilities->GetCountryId();
  regional_capabilities::CountryIdHolder japan_country_id(
      country_codes::CountryId("JP"));
  if (country_id == japan_country_id) {
    return kYahooSearchHost;
  }

  return kCruxSearchHost;
}

NewTabPageInitializer::NewTabPageInitializer(content::WebUI& web_ui)
    : web_ui_(web_ui) {}

NewTabPageInitializer::~NewTabPageInitializer() = default;

void NewTabPageInitializer::Initialize() {
  source_ = content::WebUIDataSource::CreateAndAdd(GetProfile(),
                                                   chrome::kChromeUINewTabHost);
  web_ui_->OverrideTitle(l10n_util::GetStringUTF16(IDS_NEW_TAB_TITLE));
  AddBackgroundColorToSource(source_, web_ui_->GetWebContents());

  if (GetProfile()->IsOffTheRecord() ||
      crux::ShouldNewTabShowBlankpage(GetProfile())) {
    source_->SetDefaultResource(IDR_CRUX_BLANK_NEW_TAB_HTML);
    return;
  }

  webui::SetupWebUIDataSource(source_, kCruxNewTabPageRefreshGenerated,
                              IDR_CRUX_NEW_TAB_PAGE_HTML);

  AddCSPOverrides();
  AddLoadTimeValues();
  AddStrings();
  AddPluralStrings();
  AddResourcePaths();

  AddFaviconDataSource();
  AddCustomImageDataSource();
  AddSanitizedImageDataSource();

  web_ui_->AddRequestableScheme(content::kChromeUIUntrustedScheme);

  content::URLDataSource::Add(GetProfile(),
                              std::make_unique<ThemeSource>(GetProfile()));
}

// static
void NewTabPageInitializer::MigrateProfilePrefs(PrefService* prefs) {
  // Added 2026-03: Migrate "hide all widgets" into individual widget prefs.
  if (prefs->GetBoolean(kNewTabPageHideAllWidgets)) {
    prefs->SetBoolean(kNewTabPageHideAllWidgets, false);
    prefs->SetBoolean(kNewTabPageShowRewards, false);
#if BUILDFLAG(ENABLE_CRUX_TALK)
    prefs->SetBoolean(crux_talk::prefs::kNewTabPageShowCruxTalk, false);
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN)
    prefs->SetBoolean(kNewTabPageShowCruxVPN, false);
#endif
  }
  prefs->ClearPref(kNewTabPageHideAllWidgets);

  // Added 2026-04: Set chat input visibility to hidden if the user has
  // explicitly hidden the search input.
  using crux_search_conversion::prefs::kMigratedNTPChatInputFromSearch;
  using crux_search_conversion::prefs::kShowNTPChatInput;
  using crux_search_conversion::prefs::kShowNTPSearchBox;
  if (!prefs->GetBoolean(kMigratedNTPChatInputFromSearch)) {
    prefs->SetBoolean(kMigratedNTPChatInputFromSearch, true);
    if (auto* user_value = prefs->GetUserPrefValue(kShowNTPSearchBox);
        user_value && !user_value->GetBool()) {
      prefs->SetBoolean(kShowNTPChatInput, false);
    }
  }
}

Profile* NewTabPageInitializer::GetProfile() {
  return Profile::FromWebUI(&web_ui_.get());
}

void NewTabPageInitializer::AddCSPOverrides() {
  source_->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ImgSrc,
      "img-src chrome://crux-image chrome://resources chrome://theme "
      "chrome://background-wallpaper chrome://custom-wallpaper "
      "chrome://branded-wallpaper chrome://sponsored-site-image "
      "chrome://favicon2 blob: data: 'self';");

  source_->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::FrameSrc,
      base::StrCat({"frame-src ", kNTPDynamicNewTabTakeoverUrl, ";"}));

  // Crux News uses a dedicated Trusted Types policy to parse imported OPML
  // subscription files (see crux_news .../customize/opml.ts). Append it to the
  // default policy allowlist so the default policies remain intact.
  source_->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::TrustedTypes,
      base::StrCat({webui::kDefaultTrustedTypesPolicies, " crux-news-opml;"}));
}

void NewTabPageInitializer::AddLoadTimeValues() {
  auto* profile = GetProfile();
  auto* prefs = profile->GetPrefs();

  source_->AddBoolean(
      "customBackgroundFeatureEnabled",
      !prefs->IsManagedPreference(prefs::kNtpCustomBackgroundDict));

  source_->AddString("sponsoredRichMediaBaseUrl", kNTPDynamicNewTabTakeoverUrl);

  source_->AddBoolean(
      "ntpSearchFeatureEnabled",
      base::FeatureList::IsEnabled(features::kCruxNtpSearchWidget));

  source_->AddBoolean(
      "centerNttCtaButtonFeatureEnabled",
      base::FeatureList::IsEnabled(
          ntp_background_images::features::kCenterNttCtaButton));

  source_->AddString(
      "ntpSearchDefaultHost",
      GetSearchDefaultHost(
          RegionalCapabilitiesServiceFactory::GetForProfile(profile)));

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  source_->AddBoolean("rewardsFeatureEnabled",
                      crux_rewards::IsSupportedForProfile(profile));
#else
  source_->AddBoolean("rewardsFeatureEnabled", false);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  bool vpn_feature_enabled = crux_vpn::IsCruxVPNEnabled(prefs);
#else
  bool vpn_feature_enabled = false;
#endif
  source_->AddBoolean("vpnFeatureEnabled", vpn_feature_enabled);

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  bool news_feed_update_enabled =
      base::FeatureList::IsEnabled(crux_news::features::kCruxNewsFeedUpdate);
  source_->AddBoolean("featureFlagCruxNewsFeedV2Enabled",
                      news_feed_update_enabled);
  source_->AddBoolean(
      "newsFeatureEnabled",
      news_feed_update_enabled &&
          !prefs->GetBoolean(crux_news::prefs::kCruxNewsDisabledByPolicy));
#else
  source_->AddBoolean("featureFlagCruxNewsFeedV2Enabled", false);
  source_->AddBoolean("newsFeatureEnabled", false);
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_TALK)
  source_->AddBoolean("talkFeatureEnabled",
                      !prefs->GetBoolean(crux_talk::prefs::kDisabledByPolicy));
#else
  source_->AddBoolean("talkFeatureEnabled", false);
#endif  // BUILDFLAG(ENABLE_CRUX_TALK)

  source_->AddInteger("maxCustomTopSites", ntp_tiles::kMaxNumCustomLinks);

  bool ai_chat_input_enabled = false;

#if BUILDFLAG(ENABLE_AI_CHAT)
  ai_chat_input_enabled =
      ai_chat::IsAIChatEnabled(profile->GetPrefs()) &&
      ai_chat::features::IsShowAIChatInputOnNewTabPageEnabled(
          g_browser_process->local_state(),
          crux_stats::IsFirstRun(g_browser_process->local_state()));

  // Required by Crux AI Chat UI.
  source_->AddBoolean("isMobile", false);
  source_->AddBoolean("isHistoryEnabled", false);
  source_->AddBoolean("isAIChatAgentProfileFeatureEnabled",
                      ai_chat::features::IsAIChatAgentProfileEnabled());
  source_->AddBoolean("isAIChatAgentProfile", profile->IsAIChatAgent());
  source_->AddBoolean("isConversationShareEnabled",
                      base::FeatureList::IsEnabled(
                          ai_chat::features::kAIChatConversationShare));
  source_->AddBoolean(
      "isAIChatExportJSONEnabled",
      base::FeatureList::IsEnabled(ai_chat::features::kAIChatExportJSON));
  source_->AddBoolean(
      "isWorkspaceToolsEnabled",
      base::FeatureList::IsEnabled(ai_chat::features::kAIChatWorkspaceTools));
  source_->AddBoolean(
      "isWorkspaceNativeDirectoriesEnabled",
      base::FeatureList::IsEnabled(ai_chat::features::kAIChatWorkspaceTools) &&
          ai_chat::features::kWorkspaceNativeDirectories.Get());
#endif

  source_->AddBoolean("aiChatInputEnabled", ai_chat_input_enabled);
}

void NewTabPageInitializer::AddStrings() {
  source_->AddLocalizedString("title", IDS_NEW_TAB_TITLE);
  source_->AddLocalizedStrings(webui::kCruxNewTabPageStrings);
  source_->AddLocalizedStrings(webui::kCruxNewsStrings);
  source_->AddLocalizedStrings(webui::kCruxRewardsStrings);
  source_->AddLocalizedStrings(webui::kCruxOmniboxStrings);
  source_->AddLocalizedStrings(webui::kAiChatStrings);
}

void NewTabPageInitializer::AddPluralStrings() {
  auto handler = std::make_unique<PluralStringHandler>();
  handler->AddLocalizedString("CRUX_NEWS_SOURCE_COUNT",
                              IDS_CRUX_NEWS_SOURCE_COUNT);
  handler->AddLocalizedString("REWARDS_CONNECTED_ADS_VIEWED_TEXT",
                              IDS_REWARDS_CONNECTED_ADS_VIEWED_TEXT);
  web_ui_->AddMessageHandler(std::move(handler));
}

void NewTabPageInitializer::AddResourcePaths() {
  source_->AddResourcePaths(
      {{"dylan-malval_sea-min.webp", IDR_CRUX_NEW_TAB_BACKGROUND1}});
}

void NewTabPageInitializer::AddFaviconDataSource() {
  auto* profile = GetProfile();
  content::URLDataSource::Add(
      profile, std::make_unique<FaviconSource>(
                   profile, chrome::FaviconUrlFormat::kFavicon2));
}

void NewTabPageInitializer::AddCustomImageDataSource() {
  auto* profile = GetProfile();
  auto* custom_background_service =
      CruxNTPCustomBackgroundServiceFactory::GetForContext(profile);
  if (!custom_background_service) {
    return;
  }
  auto source = std::make_unique<ntp_background_images::NTPCustomImagesSource>(
      custom_background_service);
  content::URLDataSource::Add(profile, std::move(source));
}

void NewTabPageInitializer::AddSanitizedImageDataSource() {
  auto* profile = GetProfile();
  content::URLDataSource::Add(profile,
                              std::make_unique<CruxSanitizedImageSource>(
                                  profile, /*serve_untrusted=*/false));
}

}  // namespace crux_new_tab_page_refresh

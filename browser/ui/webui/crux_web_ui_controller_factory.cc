/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_web_ui_controller_factory.h"

#include <memory>
#include <string>

#include "base/check.h"
#include "base/feature_list.h"
#include "base/memory/ptr_util.h"
#include "base/no_destructor.h"
#include "crux/browser/crux_browser_features.h"
#include "crux/browser/ntp_background/view_counter_service_factory.h"
#include "crux/browser/ui/webui/skus_internals_ui.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/skus/common/features.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/url_constants.h"
#include "components/optimization_guide/core/optimization_guide_features.h"
#include "components/optimization_guide/optimization_guide_internals/webui/url_constants.h"
#include "content/public/browser/web_contents.h"
#include "content/public/common/url_utils.h"
#include "url/gurl.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/crux_new_tab_page_ui.h"
#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_ui.h"
#include "crux/browser/ui/webui/welcome_page/crux_welcome_ui.h"
#include "crux/components/commands/common/features.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/crux_news/crux_news_controller_factory.h"
#include "crux/browser/ui/webui/crux_news_internals/crux_news_internals_ui.h"
#include "crux/components/crux_news/common/features.h"
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
#endif

#include "crux/browser/crux_vpn/vpn_utils.h"

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/webui/playlist_ui.h"
#include "crux/components/playlist/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/ui/webui/tor_internals_ui.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
#include "crux/browser/ui/webui/ai_chat/ai_chat_agent_new_tab_page_ui.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_util.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_page_ui.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_web_ui_utils.h"
#include "crux/browser/ui/webui/crux_rewards_internals_ui.h"
#endif

using content::WebUI;
using content::WebUIController;

namespace {

// A function for creating a new WebUI. The caller owns the return value, which
// may be NULL (for example, if the URL refers to an non-existent extension).
typedef WebUIController* (*WebUIFactoryFunction)(WebUI* web_ui,
                                                 const GURL& url);

WebUIController* NewWebUI(WebUI* web_ui, const GURL& url) {
  std::string_view host = url.host();
  Profile* profile = Profile::FromBrowserContext(
      web_ui->GetWebContents()->GetBrowserContext());
  CHECK(profile);
  if (host == kSkusInternalsHost) {
    return new SkusInternalsUI(web_ui, url.host());
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  } else if (host == kRewardsPageHost &&
             // We don't want to check for supported profile type here because
             // we want private windows to redirect to the regular profile.
             // Additionally, if Rewards aren't supported because of the OFAC
             // sanctions we want to show the page with an appropriate error
             // message.
             // Guest session will just show an error page.
             crux_rewards::IsSupported(
                 profile->GetPrefs(),
                 crux_rewards::IsSupportedOptions::kSkipRegionCheck)) {
    return new crux_rewards::RewardsPageUI(web_ui, url.host());
  } else if (host == kRewardsInternalsHost &&
             crux_rewards::IsSupportedForProfile(profile)) {
    return new CruxRewardsInternalsUI(web_ui, url.host());
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
#if !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  } else if (base::FeatureList::IsEnabled(
                 crux_news::features::kCruxNewsFeedUpdate) &&
             host == kCruxNewsInternalsHost) {
    return new CruxNewsInternalsUI(
        web_ui, url.host(),
        crux_news::CruxNewsControllerFactory::GetForBrowserContext(profile));
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)
  } else if (host == kWelcomeHost && !profile->IsGuestSession()) {
    return new CruxWelcomeUI(web_ui, url.host());
  } else if (host == chrome::kChromeUINewTabHost) {
    // For private profiles the webui handling kChromeUINewTabHost is configured
    // with RegisterChromeWebUIConfigs, so we should not get called here with a
    // private profile.
    DCHECK(!profile->IsIncognitoProfile() && !profile->IsTor() &&
           !profile->IsGuestSession() &&
           !profile->IsEnterpriseIsolatedModeProfile());
    // We will need to follow up on transitioning CruxNewTabUI to using
    // WebUIConfig. Currently, we can't add both CruxPrivateNewTabUI and
    // CruxNewTabUI configs in RegisterChromeWebUIConfigs because they use the
    // same origin (content::kChromeUIScheme + chrome::kChromeUINewTabHost).
#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
    if (base::FeatureList::IsEnabled(ai_chat::features::kAIChatAgentProfile) &&
        profile->IsAIChatAgent()) {
      return new AIChatAgentNewTabPageUI(web_ui);
    }
#endif
    if (base::FeatureList::IsEnabled(
            features::kCruxNewTabPageRefreshEnabled)) {
      return new CruxNewTabPageUI(web_ui);
    }
    return new CruxNewTabUI(
        web_ui, url.host(),
#if BUILDFLAG(ENABLE_CRUX_ADS)
        crux_ads::AdsServiceFactory::GetForProfile(profile),
#else
        nullptr,
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
        ntp_background_images::ViewCounterServiceFactory::GetForProfile(
            profile),
        regional_capabilities::RegionalCapabilitiesServiceFactory::
            GetForProfile(profile));
#endif  // !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_TOR)
  } else if (host == kTorInternalsHost) {
    return new TorInternalsUI(web_ui, url.host());
#endif
  }
  return nullptr;
}

// Returns a function that can be used to create the right type of WebUI for a
// tab, based on its URL. Returns NULL if the URL doesn't have WebUI associated
// with it.
WebUIFactoryFunction GetWebUIFactoryFunction(WebUI* web_ui,
                                             Profile* profile,
                                             const GURL& url) {
  // This will get called a lot to check all URLs, so do a quick check of other
  // schemes to filter out most URLs.
  //
  // This has a narrow scoper scope than content::HasWebUIScheme(url) which also
  // allows both `chrome-untrusted` and `chrome-devtools`.
  DCHECK(!url.SchemeIs("crux"));
  if (!url.SchemeIs(content::kChromeUIScheme)) {
    return nullptr;
  }

  if (
#if BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
      (base::FeatureList::IsEnabled(
           crux_news::features::kCruxNewsFeedUpdate) &&
       url.host() == kCruxNewsInternalsHost) ||
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS) && !BUILDFLAG(IS_ANDROID)
#if !BUILDFLAG(IS_ANDROID)
      // On Android New Tab is a native page implemented in Java, so no need
      // in WebUI.
      url.host() == chrome::kChromeUINewTabHost ||
      url.host() == chrome::kChromeUISettingsHost ||
      ((url.host() == kWelcomeHost || url.host() == kWelcomeURL) &&
       !profile->IsGuestSession()) ||
#endif  // !BUILDFLAG(IS_ANDROID)
#if BUILDFLAG(ENABLE_TOR)
      url.host() == kTorInternalsHost ||
#endif
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      url.host() == kRewardsPageHost || url.host() == kRewardsInternalsHost ||
#endif
      (url.host() == kSkusInternalsHost &&
       base::FeatureList::IsEnabled(skus::features::kSkusFeature))) {
    return &NewWebUI;
  }

  return nullptr;
}

}  // namespace

WebUI::TypeID CruxWebUIControllerFactory::GetWebUIType(
    content::BrowserContext* browser_context,
    const GURL& url) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  if (crux_rewards::ShouldBlockRewardsWebUI(browser_context, url)) {
    return WebUI::kNoWebUI;
  }
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (base::FeatureList::IsEnabled(playlist::features::kPlaylist)) {
    if (playlist::PlaylistUI::ShouldBlockPlaylistWebUI(browser_context, url)) {
      return WebUI::kNoWebUI;
    }
  }
#endif

  // Early return to prevent upstream create its WebUI.
  if (url.host() == optimization_guide_internals::
                        kChromeUIOptimizationGuideInternalsHost &&
      !optimization_guide::features::IsOptimizationHintsEnabled()) {
    return WebUI::kNoWebUI;
  }

  Profile* profile = Profile::FromBrowserContext(browser_context);
  WebUIFactoryFunction function =
      GetWebUIFactoryFunction(nullptr, profile, url);
  if (function) {
    return reinterpret_cast<WebUI::TypeID>(function);
  }
  return ChromeWebUIControllerFactory::GetWebUIType(browser_context, url);
}

std::unique_ptr<WebUIController>
CruxWebUIControllerFactory::CreateWebUIControllerForURL(WebUI* web_ui,
                                                         const GURL& url) {
  Profile* profile = Profile::FromWebUI(web_ui);
  WebUIFactoryFunction function = GetWebUIFactoryFunction(web_ui, profile, url);
  if (!function) {
    return ChromeWebUIControllerFactory::CreateWebUIControllerForURL(web_ui,
                                                                     url);
  }

  return base::WrapUnique((*function)(web_ui, url));
}

// static
CruxWebUIControllerFactory* CruxWebUIControllerFactory::GetInstance() {
  static base::NoDestructor<CruxWebUIControllerFactory> instance;
  return instance.get();
}

CruxWebUIControllerFactory::CruxWebUIControllerFactory() = default;

CruxWebUIControllerFactory::~CruxWebUIControllerFactory() = default;

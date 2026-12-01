// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_ui.h"

#include <utility>

#include "base/check.h"
#include "base/feature_list.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/new_tab/new_tab_shows_options.h"
#include "crux/browser/ntp_background/crux_ntp_custom_background_service_factory.h"
#include "crux/browser/ui/crux_ui_features.h"
#include "crux/browser/ui/webui/crux_new_tab_page_refresh/new_tab_page_initializer.h"
#include "crux/browser/ui/webui/crux_sanitized_image_source.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_message_handler.h"
#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_page_handler.h"
#include "crux/browser/ui/webui/new_tab_page/top_sites_message_handler.h"
#include "crux/components/crux_ads/core/browser/service/ads_service.h"
#include "crux/components/crux_new_tab/resources/grit/crux_new_tab_generated_map.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/misc_metrics/new_tab_metrics.h"
#include "crux/components/ntp_background_images/browser/ntp_custom_images_source.h"
#include "crux/components/ntp_background_images/browser/sponsored_content/new_tab_takeover/dynamic/ntp_dynamic_new_tab_takeover_ad_event_handler.h"
#include "crux/components/ntp_background_images/browser/view_counter_service.h"
#include "crux/components/ntp_background_images/common/url_constants.h"
#include "chrome/browser/contextual_search/contextual_search_service_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/search_engines/template_url_service_factory.h"
#include "chrome/browser/themes/theme_syncable_service.h"
#include "chrome/browser/ui/webui/searchbox/realbox_handler.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "chrome/common/pref_names.h"
#include "components/contextual_search/contextual_search_service.h"
#include "components/contextual_search/contextual_search_session_handle.h"
#include "components/country_codes/country_codes.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_webui_strings.h"
#include "components/omnibox/browser/searchbox.mojom.h"
#include "components/prefs/pref_service.h"
#include "components/strings/grit/components_strings.h"
#include "content/public/browser/navigation_controller.h"
#include "content/public/browser/navigation_entry.h"
#include "content/public/browser/url_data_source.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/url_constants.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "third_party/abseil-cpp/absl/strings/str_format.h"
#include "ui/base/l10n/l10n_util.h"

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/crux_news/crux_news_controller_factory.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/crux_vpn_service_factory.h"
#include "crux/components/crux_vpn/browser/crux_vpn_service.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#endif

using ntp_background_images::NTPCustomImagesSource;

CruxNewTabUI::CruxNewTabUI(
    content::WebUI* web_ui,
    std::string_view name,
    crux_ads::AdsService* ads_service,
    ntp_background_images::ViewCounterService* view_counter_service,
    regional_capabilities::RegionalCapabilitiesService* regional_capabilities)
    : ui::MojoWebUIController(
          web_ui,
          true /* Needed for legacy non-mojom message handler */),
      page_factory_receiver_(this),
      regional_capabilities_(regional_capabilities) {
  content::WebContents* web_contents = web_ui->GetWebContents();
  CHECK(web_contents);

  content::NavigationEntry* navigation_entry =
      web_contents->GetController().GetLastCommittedEntry();
  const bool was_restored = navigation_entry && navigation_entry->IsRestored();

  Profile* profile = Profile::FromWebUI(web_ui);
  web_ui->OverrideTitle(l10n_util::GetStringUTF16(IDS_NEW_TAB_TITLE));

  if (crux::ShouldNewTabShowBlankpage(profile)) {
    content::WebUIDataSource* source =
        content::WebUIDataSource::CreateAndAdd(profile, std::string(name));
    source->SetDefaultResource(IDR_CRUX_BLANK_NEW_TAB_HTML);
    AddBackgroundColorToSource(source, web_contents);
    return;
  }

  // Non blank NTP.
  content::WebUIDataSource* source = CreateAndAddWebUIDataSource(
      web_ui, name, kCruxNewTabGenerated, IDR_CRUX_NEW_TAB_HTML);

  web_ui->AddRequestableScheme(content::kChromeUIUntrustedScheme);

  AddBackgroundColorToSource(source, web_contents);

  // Lottie animations tick on a worker thread and requires the document CSP to
  // be set to "worker-src blob: 'self';".
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::WorkerSrc,
      "worker-src blob: chrome://resources 'self';");

  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::TrustedTypes,
      "trusted-types static-types lottie-worker-script-loader "
      "lit-html-desktop crux-news-opml;");

  source->AddBoolean("featureCustomBackgroundEnabled",
                     !profile->GetPrefs()->IsManagedPreference(
                         prefs::kNtpCustomBackgroundDict));

  // Let frontend know about feature flags
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  source->AddBoolean("featureFlagCruxNewsPromptEnabled",
                     base::FeatureList::IsEnabled(
                         crux_news::features::kCruxNewsCardPeekFeature));

  source->AddBoolean(
      "featureFlagCruxNewsFeedV2Enabled",
      base::FeatureList::IsEnabled(crux_news::features::kCruxNewsFeedUpdate));
#else
  source->AddBoolean("featureFlagCruxNewsPromptEnabled", false);
  source->AddBoolean("featureFlagCruxNewsFeedV2Enabled", false);
#endif

  source->AddBoolean(
      "featureFlagSearchWidget",
      base::FeatureList::IsEnabled(features::kCruxNtpSearchWidget));
  source->AddString(
      "searchWidgetDefaultHost",
      crux_new_tab_page_refresh::GetSearchDefaultHost(regional_capabilities_));

  source->AddString("newTabTakeoverLearnMoreLinkUrl",
                    ntp_background_images::kNewTabTakeoverLearnMoreLinkUrl);

  source->AddBoolean("vpnWidgetSupported",
#if BUILDFLAG(ENABLE_CRUX_VPN)
                     crux_vpn::IsCruxVPNEnabled(profile->GetPrefs())
#else
                     false
#endif
  );

  web_ui->AddMessageHandler(base::WrapUnique(
      CruxNewTabMessageHandler::Create(source, profile, was_restored)));
  web_ui->AddMessageHandler(std::make_unique<TopSitesMessageHandler>(profile));

  // For custom background images.
  if (auto* ntp_custom_background_images_service =
          CruxNTPCustomBackgroundServiceFactory::GetForContext(profile)) {
    content::URLDataSource::Add(profile,
                                std::make_unique<NTPCustomImagesSource>(
                                    ntp_custom_background_images_service));
  }

  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::FrameSrc,
      absl::StrFormat("frame-src %s;", kNTPDynamicNewTabTakeoverUrl));
  source->AddString("ntpNewTabTakeoverDynamicContentUrl",
                    kNTPDynamicNewTabTakeoverUrl);

  sponsored_content_ad_event_handler_ = std::make_unique<
      ntp_background_images::NTPDynamicNewTabTakeoverAdEventHandler>(
      ads_service);

  source->AddLocalizedStrings(webui::kCruxNewsStrings);

  // Add a SanitizedImageSource to allow fetching images for Crux News.
  content::URLDataSource::Add(profile,
                              std::make_unique<CruxSanitizedImageSource>(
                                  profile, /*serve_untrusted=*/false));

  content::URLDataSource::Add(profile, std::make_unique<ThemeSource>(profile));
}

CruxNewTabUI::~CruxNewTabUI() = default;

#if BUILDFLAG(ENABLE_CRUX_NEWS)
void CruxNewTabUI::BindInterface(
    mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  CHECK(profile);
  // Wire up JS mojom to service
  auto* crux_news_controller =
      crux_news::CruxNewsControllerFactory::GetForBrowserContext(profile);
  if (crux_news_controller) {
    crux_news_controller->Bind(std::move(receiver));
  }
}
#endif

void CruxNewTabUI::BindInterface(
    mojo::PendingReceiver<crux_new_tab_page::mojom::PageHandlerFactory>
        pending_receiver) {
  if (page_factory_receiver_.is_bound()) {
    page_factory_receiver_.reset();
  }

  page_factory_receiver_.Bind(std::move(pending_receiver));
}

void CruxNewTabUI::BindInterface(
    mojo::PendingReceiver<searchbox::mojom::PageHandlerFactory>
        pending_receiver) {
  if (searchbox_page_factory_receiver_.is_bound()) {
    searchbox_page_factory_receiver_.reset();
  }
  searchbox_page_factory_receiver_.Bind(std::move(pending_receiver));
}

#if BUILDFLAG(ENABLE_CRUX_VPN)
void CruxNewTabUI::BindInterface(
    mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler>
        pending_vpn_service_handler) {
  auto* profile = Profile::FromWebUI(web_ui());
  CHECK(profile);
  auto* vpn_service = crux_vpn::CruxVpnServiceFactory::GetForProfile(profile);
  if (vpn_service) {
    vpn_service->BindInterface(std::move(pending_vpn_service_handler));
  }
}
#endif

contextual_search::ContextualSearchSessionHandle*
CruxNewTabUI::GetContextualSessionHandle() {
  if (!session_handle_) {
    auto* service = ContextualSearchServiceFactory::GetForProfile(
        Profile::FromWebUI(web_ui()));
    if (service) {
      session_handle_ = service->CreateSession(
          std::make_unique<
              contextual_search::ContextualSearchContextController::
                  ConfigParams>(),
          contextual_search::ContextualSearchSource::kOmnibox,
          /*invocation_source=*/std::nullopt);
    }
  }
  return session_handle_.get();
}

void CruxNewTabUI::CreatePageHandler(
    mojo::PendingRemote<searchbox::mojom::Page> pending_page,
    mojo::PendingReceiver<searchbox::mojom::PageHandler> pending_page_handler) {
  realbox_handler_ = std::make_unique<RealboxHandler>(
      std::move(pending_page_handler), std::move(pending_page),
      Profile::FromWebUI(web_ui()), web_ui()->GetWebContents(),
      base::BindRepeating(&CruxNewTabUI::GetContextualSessionHandle,
                          base::Unretained(this)));
}

void CruxNewTabUI::CreatePageHandler(
    mojo::PendingRemote<crux_new_tab_page::mojom::Page> pending_page,
    mojo::PendingReceiver<crux_new_tab_page::mojom::PageHandler>
        pending_page_handler,
    mojo::PendingReceiver<crux_new_tab_page::mojom::NewTabMetrics>
        pending_new_tab_metrics,
    mojo::PendingReceiver<
        ntp_background_images::mojom::SponsoredContentAdEventHandler>
        pending_sponsored_content_ad_event_handler) {
  DCHECK(pending_page.is_valid());
  Profile* profile = Profile::FromWebUI(web_ui());
  page_handler_ = std::make_unique<CruxNewTabPageHandler>(
      std::move(pending_page_handler), std::move(pending_page), profile,
      web_ui()->GetWebContents());
  g_crux_browser_process->process_misc_metrics()->new_tab_metrics()->Bind(
      std::move(pending_new_tab_metrics));
  sponsored_content_ad_event_handler_->Bind(
      std::move(pending_sponsored_content_ad_event_handler));
}

WEB_UI_CONTROLLER_TYPE_IMPL(CruxNewTabUI)

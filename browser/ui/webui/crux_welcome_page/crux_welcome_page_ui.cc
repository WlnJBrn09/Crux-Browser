// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_ui.h"

#include <utility>

#include "base/check_deref.h"
#include "base/containers/flat_set.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/memory/weak_ptr.h"
#include "base/task/single_thread_task_runner.h"
#include "base/time/time.h"
#include "crux/browser/resources/crux_welcome_page/grit/crux_welcome_page_generated_map.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page.mojom.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.h"
#include "crux/browser/ui/webui/crux_welcome_page/welcome_page_features.h"
#include "crux/browser/ui/webui/crux_welcome_page/welcome_page_handler.h"
#include "crux/browser/ui/webui/settings/crux_import_bulk_data_handler.h"
#include "crux/components/crux_education/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/p3a/pref_names.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/search/background/ntp_custom_background_service_factory.h"
#include "chrome/browser/themes/theme_service_factory.h"
#include "chrome/browser/ui/webui/cr_components/theme_color_picker/theme_color_picker_handler.h"
#include "chrome/browser/ui/webui/settings/settings_default_browser_handler.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "components/country_codes/country_codes.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_strings.h"
#include "components/grit/crux_components_webui_strings.h"
#include "components/metrics/metrics_pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/regional_capabilities/regional_capabilities_prefs.h"
#include "content/public/browser/page_navigator.h"
#include "content/public/browser/url_data_source.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/url_constants.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/base/page_transition_types.h"
#include "ui/webui/webui_util.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
#include "crux/browser/ui/webui/crux_education/crux_education_server_checker.h"
#include "crux/components/crux_education/features.h"
#include "services/network/public/cpp/shared_url_loader_factory.h"
#endif

namespace {

inline constexpr char kCruxWelcomePageHost[] = "welcome-new";

inline constexpr char kJapanWelcomeURL[] =
    "https://brave.com/ja/desktop-ntp-tutorial";

void OpenJapanWelcomePage(base::WeakPtr<content::WebContents> web_contents) {
  if (!web_contents) {
    return;
  }
  web_contents->OpenURL(content::OpenURLParams(
                            GURL(kJapanWelcomeURL), content::Referrer(),
                            ui::mojom::WindowOpenDisposition::kNewBackgroundTab,
                            ui::PAGE_TRANSITION_AUTO_TOPLEVEL, false),
                        /*navigation_handle_callback=*/{});
}

bool IsJapanCountryId(PrefService* prefs) {
  auto country_id = country_codes::CountryId::Deserialize(
      prefs->GetInteger(regional_capabilities::prefs::kCountryIDAtInstall));
  return country_id == country_codes::CountryId("JP");
}

}  // namespace

CruxWelcomePageUI::CruxWelcomePageUI(content::WebUI* web_ui)
    : ui::MojoWebUIController(web_ui, /*enable_chrome_send=*/true) {
  auto* profile = Profile::FromWebUI(web_ui);
  content::WebUIDataSource* source =
      content::WebUIDataSource::CreateAndAdd(profile, kCruxWelcomePageHost);

  webui::SetupWebUIDataSource(source, kCruxWelcomePageGenerated,
                              IDR_CRUX_WELCOME_PAGE_HTML);

  AddBackgroundColorToSource(source, web_ui->GetWebContents());

  // Serves chrome://theme/colors.css, which the browser preview uses to match
  // the colors of the surrounding browser chrome.
  content::URLDataSource::Add(profile, std::make_unique<ThemeSource>(profile));

  web_ui->AddMessageHandler(
      std::make_unique<settings::CruxImportBulkDataHandler>());
  web_ui->AddMessageHandler(
      std::make_unique<settings::DefaultBrowserHandler>());

  source->AddLocalizedStrings(webui::kCruxWelcomePageStrings);

  PrefService* local_state = g_browser_process->local_state();
  source->AddBoolean("isCrashReportingPrefManaged",
                     local_state->IsManagedPreference(
                         metrics::prefs::kMetricsReportingEnabled));
  source->AddBoolean("isP3APrefManaged",
                     local_state->IsManagedPreference(p3a::kP3AEnabled));
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
  source->AddBoolean(
      "isWebDiscoveryPrefManaged",
      profile->GetPrefs()->IsManagedPreference(kWebDiscoveryEnabled));
#else
  source->AddBoolean("isWebDiscoveryPrefManaged", false);
#endif  // BUILDFLAG(ENABLE_WEB_DISCOVERY)
  source->AddBoolean("webDiscoveryFeatureEnabled",
                     BUILDFLAG(ENABLE_WEB_DISCOVERY));

  using crux_welcome_page::mojom::Feature;
  auto features = crux_welcome_page::GetAvailableFeatures(profile);
  source->AddBoolean("aiChatFeatureEnabled",
                     features.contains(Feature::kAIChat));
  source->AddBoolean("walletFeatureEnabled",
                     features.contains(Feature::kWallet));
  source->AddBoolean("rewardsFeatureEnabled",
                     features.contains(Feature::kRewards));
  source->AddBoolean("vpnFeatureEnabled", features.contains(Feature::kVPN));

  PrefService* prefs = profile->GetPrefs();
  if (!prefs->GetBoolean(crux_welcome_page::prefs::kHasSeenCruxWelcomePage) &&
      IsJapanCountryId(prefs)) {
    base::SingleThreadTaskRunner::GetCurrentDefault()->PostDelayedTask(
        FROM_HERE,
        base::BindOnce(&OpenJapanWelcomePage,
                       web_ui->GetWebContents()->GetWeakPtr()),
        base::Seconds(3));
  }
  prefs->SetBoolean(crux_welcome_page::prefs::kHasSeenCruxWelcomePage, true);
}

CruxWelcomePageUI::~CruxWelcomePageUI() = default;

void CruxWelcomePageUI::BindInterface(
    mojo::PendingReceiver<crux_welcome_page::mojom::WelcomePageHandler>
        receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  page_handler_ = std::make_unique<crux_welcome_page::WelcomePageHandler>(
      std::move(receiver), crux_welcome_page::GetAvailableFeatures(profile),
      ThemeServiceFactory::GetForProfile(profile), profile->GetPrefs(),
      g_browser_process->local_state());

#if BUILDFLAG(ENABLE_CRUX_EDUCATION)
  if (base::FeatureList::IsEnabled(
          crux_education::features::kShowGettingStartedPage)) {
    page_handler_->SetEducationServerChecker(
        std::make_unique<crux_education::CruxEducationServerChecker>(
            CHECK_DEREF(profile->GetPrefs()), profile->GetURLLoaderFactory()));
  }
#endif  // BUILDFLAG(ENABLE_CRUX_EDUCATION)
}

void CruxWelcomePageUI::BindInterface(
    mojo::PendingReceiver<
        theme_color_picker::mojom::ThemeColorPickerHandlerFactory> receiver) {
  theme_color_picker_handler_factory_receiver_.reset();
  theme_color_picker_handler_factory_receiver_.Bind(std::move(receiver));
}

void CruxWelcomePageUI::CreateThemeColorPickerHandler(
    mojo::PendingRemote<theme_color_picker::mojom::ThemeColorPickerClient>
        client,
    mojo::PendingReceiver<theme_color_picker::mojom::ThemeColorPickerHandler>
        handler) {
  auto* profile = Profile::FromWebUI(web_ui());
  theme_color_picker_handler_ = std::make_unique<ThemeColorPickerHandler>(
      std::move(handler), std::move(client),
      NtpCustomBackgroundServiceFactory::GetForProfile(profile),
      web_ui()->GetWebContents());
}

WEB_UI_CONTROLLER_TYPE_IMPL(CruxWelcomePageUI)

CruxWelcomePageUIConfig::CruxWelcomePageUIConfig()
    : DefaultWebUIConfig(content::kChromeUIScheme, kCruxWelcomePageHost) {}

bool CruxWelcomePageUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  auto* profile = Profile::FromBrowserContext(browser_context);
  return !profile->IsGuestSession();
}

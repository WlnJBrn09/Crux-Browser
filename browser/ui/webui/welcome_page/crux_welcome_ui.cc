/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/welcome_page/crux_welcome_ui.h"

#include <algorithm>
#include <memory>
#include <string>

#include "base/check.h"
#include "base/feature_list.h"
#include "base/memory/raw_ptr.h"
#include "base/task/single_thread_task_runner.h"
#include "crux/browser/crux_browser_features.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/browser/ui/webui/crux_welcome_page/crux_welcome_page_prefs.h"
#include "crux/browser/ui/webui/settings/crux_import_bulk_data_handler.h"
#include "crux/browser/ui/webui/settings/crux_search_engines_handler.h"
#include "crux/browser/ui/webui/welcome_page/welcome_dom_handler.h"
#include "crux/components/crux_welcome/common/features.h"
#include "crux/components/crux_welcome/resources/grit/crux_welcome_generated_map.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/p3a/pref_names.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#include "chrome/browser/ui/webui/settings/settings_default_browser_handler.h"
#include "chrome/browser/ui/webui/theme_source.h"
#include "chrome/common/pref_names.h"
#include "chrome/grit/branded_strings.h"
#include "components/country_codes/country_codes.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_strings.h"
#include "components/metrics/metrics_pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/regional_capabilities/regional_capabilities_prefs.h"
#include "content/public/browser/gpu_data_manager.h"
#include "content/public/browser/page_navigator.h"
#include "content/public/browser/url_data_source.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "services/network/public/mojom/content_security_policy.mojom-shared.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

namespace {

constexpr webui::LocalizedString kLocalizedStrings[] = {
    {"headerText", IDS_WELCOME_HEADER},
    {"cruxWelcomeTitle", IDS_CRUX_WELCOME_TITLE},
    {"cruxWelcomeDesc", IDS_CRUX_WELCOME_DESC},
    {"cruxWelcomeImportSettingsTitle",
     IDS_CRUX_WELCOME_IMPORT_SETTINGS_TITLE},
    {"cruxWelcomeImportSettingsDesc", IDS_CRUX_WELCOME_IMPORT_SETTINGS_DESC},
    {"cruxWelcomeSelectProfileLabel", IDS_CRUX_WELCOME_SELECT_PROFILE_LABEL},
    {"cruxWelcomeSelectProfileDesc", IDS_CRUX_WELCOME_SELECT_PROFILE_DESC},
    {"cruxWelcomeImportButtonLabel", IDS_CRUX_WELCOME_IMPORT_BUTTON_LABEL},
    {"cruxWelcomeImportProfilesButtonLabel",
     IDS_CRUX_WELCOME_IMPORT_PROFILES_BUTTON_LABEL},
    {"cruxWelcomeSkipButtonLabel", IDS_CRUX_WELCOME_SKIP_BUTTON_LABEL},
    {"cruxWelcomeBackButtonLabel", IDS_CRUX_WELCOME_BACK_BUTTON_LABEL},
    {"cruxWelcomeNextButtonLabel", IDS_CRUX_WELCOME_NEXT_BUTTON_LABEL},
    {"cruxWelcomeFinishButtonLabel", IDS_CRUX_WELCOME_FINISH_BUTTON_LABEL},
    {"cruxWelcomeSetDefaultButtonLabel",
     IDS_CRUX_WELCOME_SET_DEFAULT_BUTTON_LABEL},
    {"cruxWelcomeSelectAllButtonLabel",
     IDS_CRUX_WELCOME_SELECT_ALL_BUTTON_LABEL},
    {"cruxWelcomeHelpImproveCruxTitle",
     IDS_CRUX_WELCOME_HELP_IMPROVE_CRUX_TITLE},
    {"cruxWelcomeStabilityDiagnosticsTitle",
     IDS_CRUX_WELCOME_STABILITY_DIAGNOSTICS_TITLE},
    {"cruxWelcomeSendReportsLabel", IDS_CRUX_WELCOME_SEND_REPORTS_LABEL},
    {"cruxWelcomeSendInsightsLabel", IDS_CRUX_WELCOME_SEND_INSIGHTS_LABEL},
    {"cruxWelcomeSetupCompleteLabel", IDS_CRUX_WELCOME_SETUP_COMPLETE_LABEL},
    {"cruxWelcomeChangeSettingsNote", IDS_CRUX_WELCOME_CHANGE_SETTINGS_NOTE},
    {"cruxWelcomePrivacyPolicyNote", IDS_CRUX_WELCOME_PRIVACY_POLICY_NOTE},
    {"cruxWelcomeSelectThemeLabel", IDS_CRUX_WELCOME_SELECT_THEME_LABEL},
    {"cruxWelcomeSelectThemeNote", IDS_CRUX_WELCOME_SELECT_THEME_NOTE},
    {"cruxWelcomeSelectThemeSystemLabel",
     IDS_CRUX_WELCOME_SELECT_THEME_SYSTEM_LABEL},
    {"cruxWelcomeSelectThemeLightLabel",
     IDS_CRUX_WELCOME_SELECT_THEME_LIGHT_LABEL},
    {"cruxWelcomeSelectThemeDarkLabel",
     IDS_CRUX_WELCOME_SELECT_THEME_DARK_LABEL},
    {"cruxWelcomeHelpWDPTitle", IDS_CRUX_WELCOME_HELP_WDP_TITLE},
    {"cruxWelcomeHelpWDPSubtitle", IDS_CRUX_WELCOME_HELP_WDP_SUBTITLE},
    {"cruxWelcomeHelpWDPDescription", IDS_CRUX_WELCOME_HELP_WDP_DESCRIPTION},
    {"cruxWelcomeHelpWDPLearnMore", IDS_CRUX_WELCOME_HELP_WDP_LEARN_MORE},
    {"cruxWelcomeHelpWDPAccept", IDS_CRUX_WELCOME_HELP_WDP_ACCEPT},
    {"cruxWelcomeHelpWDPReject", IDS_CRUX_WELCOME_HELP_WDP_REJECT}};

void OpenJapanWelcomePage(Profile* profile) {
  auto* browser =
      ProfileBrowserCollection::GetForProfile(profile)->FindTabbedBrowser();
  if (browser) {
    content::OpenURLParams open_params(
        GURL("https://brave.com/ja/desktop-ntp-tutorial"), content::Referrer(),
        ui::mojom::WindowOpenDisposition::kNewBackgroundTab,
        ui::PAGE_TRANSITION_AUTO_TOPLEVEL, false);
    browser->OpenURL(open_params, /*navigation_handle_callback=*/{});
  }
}

}  // namespace

CruxWelcomeUI::CruxWelcomeUI(content::WebUI* web_ui, std::string_view name)
    : WebUIController(web_ui) {
  content::WebUIDataSource* source = CreateAndAddWebUIDataSource(
      web_ui, name, kCruxWelcomeGenerated, IDR_CRUX_WELCOME_HTML);

  // Lottie animations tick on a worker thread and requires the document CSP to
  // be set to "worker-src blob: 'self';".
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::WorkerSrc,
      "worker-src blob: chrome://resources 'self';");

  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::TrustedTypes,
      "trusted-types static-types lottie-worker-script-loader;");

  web_ui->AddMessageHandler(
      std::make_unique<WelcomeDOMHandler>(Profile::FromWebUI(web_ui)));
  web_ui->AddMessageHandler(
      std::make_unique<settings::CruxImportBulkDataHandler>());
  web_ui->AddMessageHandler(
      std::make_unique<settings::DefaultBrowserHandler>());  // set default
                                                             // browser

  Profile* profile = Profile::FromWebUI(web_ui);
  CHECK(profile);
  // added to allow front end to read/modify default search engine
  web_ui->AddMessageHandler(std::make_unique<
                            settings::CruxSearchEnginesHandler>(
      profile,
      regional_capabilities::RegionalCapabilitiesServiceFactory::GetForProfile(
          profile)));

  // Open additional page in Japanese region
  country_codes::CountryId country_id =
      country_codes::CountryId::Deserialize(profile->GetPrefs()->GetInteger(
          regional_capabilities::prefs::kCountryIDAtInstall));
  const bool is_jpn = country_id == country_codes::CountryId("JP");
  if (!profile->GetPrefs()->GetBoolean(
          crux_welcome_page::prefs::kHasSeenCruxWelcomePage)) {
    if (is_jpn) {
      base::SingleThreadTaskRunner::GetCurrentDefault()->PostDelayedTask(
          FROM_HERE, base::BindOnce(&OpenJapanWelcomePage, profile),
          base::Seconds(3));
    }
  }

  for (const auto& str : kLocalizedStrings) {
    std::u16string l10n_str = l10n_util::GetStringUTF16(str.id);
    source->AddString(str.name, l10n_str);
  }

  // Variables considered when determining which onboarding cards to show
  source->AddString("countryString", country_id.CountryCode());
  source->AddBoolean(
      "showRewardsCard",
      base::FeatureList::IsEnabled(crux_welcome::features::kShowRewardsCard));

  source->AddBoolean(
      "hardwareAccelerationEnabledAtStartup",
      content::GpuDataManager::GetInstance()->HardwareAccelerationEnabled());

  // Add managed state information for welcome flow logic
  PrefService* local_state = g_browser_process->local_state();
  source->AddBoolean(
      "isWebDiscoveryEnabledManaged",
#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
      profile->GetPrefs()->IsManagedPreference(kWebDiscoveryEnabled));
#else
      false);
#endif
  source->AddBoolean("isMetricsReportingEnabledManaged",
                     local_state->IsManagedPreference(
                         metrics::prefs::kMetricsReportingEnabled));
  source->AddBoolean("isP3AEnabledManaged",
                     local_state->IsManagedPreference(p3a::kP3AEnabled));
  // settings::DefaultBrowserHandler CHECK-fails if the WebUI asks it to set the
  // default browser while the policy forbids it, so don't offer the action.
  source->AddBoolean(
      "isDefaultBrowserDisabledByPolicy",
      local_state->IsManagedPreference(prefs::kDefaultBrowserSettingEnabled) &&
          !local_state->GetBoolean(prefs::kDefaultBrowserSettingEnabled));

  profile->GetPrefs()->SetBoolean(
      crux_welcome_page::prefs::kHasSeenCruxWelcomePage, true);

  AddBackgroundColorToSource(source, web_ui->GetWebContents());

  content::URLDataSource::Add(profile,
                              std::make_unique<ThemeSource>(profile, true));
}

CruxWelcomeUI::~CruxWelcomeUI() = default;

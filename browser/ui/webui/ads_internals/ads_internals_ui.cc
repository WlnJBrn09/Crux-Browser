// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/ads_internals/ads_internals_ui.h"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>

#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "crux/browser/crux_ads/ads_service_factory.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/crux_ads/browser/component_updater/component_util.h"
#include "crux/components/crux_ads/browser/resources/grit/ads_internals_generated_map.h"
#include "crux/components/crux_ads/core/public/ads_internals/ads_internals_verbose_mode_feature.h"
#include "crux/components/crux_ads/core/public/common/locale/locale_util.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/browser/ntp_background_images_service.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/new_tab_page/prefs/ntp_pref_names.h"
#include "chrome/browser/profiles/profile.h"
#include "components/component_updater/component_updater_service.h"
#include "components/crx_file/id_util.h"
#include "components/grit/crux_components_resources.h"
#include "components/prefs/pref_service.h"
#include "components/variations/service/variations_service.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "crypto/sha2.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "base/feature_list.h"
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/components/crux_rewards/core/features.h"
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

namespace {

crux_rewards::RewardsService* GetRewardsServiceForWebUI(
    content::WebUI* web_ui) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  return crux_rewards::RewardsServiceFactory::GetForProfile(
      Profile::FromWebUI(web_ui));
#else
  return nullptr;
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
}

bool IsVerboseLoggingEnabled() {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  return base::FeatureList::IsEnabled(
      crux_rewards::features::kVerboseLoggingFeature);
#else
  return false;
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
}

AdsInternalsHandler::GetComponentIdCallback
GetNtpSponsoredImagesComponentIdCallback() {
  auto* const ntp_background_images_service =
      g_crux_browser_process->ntp_background_images_service();
  if (!ntp_background_images_service) {
    return AdsInternalsHandler::GetComponentIdCallback();
  }

  return base::BindRepeating(
      [](ntp_background_images::NTPBackgroundImagesService* service) {
        return service->GetSponsoredImagesComponentId();
      },
      base::Unretained(ntp_background_images_service));
}

AdsInternalsHandler::GetComponentIdCallback
GetCountryResourceComponentIdCallback() {
  return base::BindRepeating([]() -> std::optional<std::string> {
    // The text classification, purchase intent, and anti-targeting resources
    // all ship inside the two component-updater components below (one per
    // country, one per language) rather than having their own individual
    // component IDs. See `ResourceComponent::RegisterCountryComponent`/
    // `RegisterLanguageComponent`.
    const std::optional<std::array<uint8_t, crypto::kSHA256Length>>
        public_key_sha256 = crux_ads::GetComponentPublicKeySHA256(
            crux_ads::CurrentCountryCode());
    if (!public_key_sha256) {
      return std::nullopt;
    }
    return crx_file::id_util::GenerateIdFromHash(*public_key_sha256);
  });
}

AdsInternalsHandler::GetComponentIdCallback
GetLanguageResourceComponentIdCallback() {
  return base::BindRepeating([]() -> std::optional<std::string> {
    // Same rationale as `GetCountryResourceComponentIdCallback` above.
    const std::optional<std::array<uint8_t, crypto::kSHA256Length>>
        public_key_sha256 = crux_ads::GetComponentPublicKeySHA256(
            crux_ads::CurrentLanguageCode());
    if (!public_key_sha256) {
      return std::nullopt;
    }
    return crx_file::id_util::GenerateIdFromHash(*public_key_sha256);
  });
}

AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback
GetIsSponsoredImagesLoadedCallback() {
  auto* const ntp_background_images_service =
      g_crux_browser_process->ntp_background_images_service();
  if (!ntp_background_images_service) {
    return AdsInternalsHandler::GetIsSponsoredImagesLoadedCallback();
  }

  return base::BindRepeating(
      [](ntp_background_images::NTPBackgroundImagesService* service) {
        return service->GetNewTabTakeover(
                   /*supports_dynamic_new_tab_takeover=*/true) != nullptr;
      },
      base::Unretained(ntp_background_images_service));
}

AdsInternalsHandler::GetComponentIdCallback
GetNtpSponsoredImagesManifestVersionCallback() {
  auto* const ntp_background_images_service =
      g_crux_browser_process->ntp_background_images_service();
  auto* const component_update_service = g_browser_process->component_updater();
  if (!ntp_background_images_service || !component_update_service) {
    return AdsInternalsHandler::GetComponentIdCallback();
  }

  return base::BindRepeating(
      [](ntp_background_images::NTPBackgroundImagesService* service,
         component_updater::ComponentUpdateService* component_update_service)
          -> std::optional<std::string> {
        const std::optional<std::string>& component_id =
            service->GetSponsoredImagesComponentId();
        if (!component_id) {
          return std::nullopt;
        }

        for (const auto& component :
             component_update_service->GetComponents()) {
          if (component.id == *component_id) {
            return component.version.GetString();
          }
        }

        return std::nullopt;
      },
      base::Unretained(ntp_background_images_service),
      base::Unretained(component_update_service));
}

AdsInternalsHandler::GetIsSponsoredTilesShownCallback
GetIsSponsoredTilesShownCallback(PrefService* prefs) {
  return base::BindRepeating(
      [](PrefService* prefs) {
        return prefs->GetBoolean(ntp_prefs::kNtpShortcutsVisible) &&
               prefs->GetBoolean(crux_ads::prefs::kSponsoredEnabled);
      },
      base::Unretained(prefs));
}

}  // namespace

bool AdsInternalsUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  auto* profile = Profile::FromBrowserContext(browser_context);
  return !profile->IsIncognitoProfile() &&
         !profile->IsEnterpriseIsolatedModeProfile() &&
         !profile->GetPrefs()->GetBoolean(
             crux_rewards::prefs::kDisabledByPolicy);
}

AdsInternalsUI::AdsInternalsUI(content::WebUI* web_ui)
    : content::WebUIController(web_ui),
      handler_(crux_ads::AdsServiceFactory::GetForProfile(
                   Profile::FromWebUI(web_ui)),
               *Profile::FromWebUI(web_ui)->GetPrefs(),
               g_browser_process->variations_service(),
               GetNtpSponsoredImagesComponentIdCallback(),
               GetCountryResourceComponentIdCallback(),
               GetLanguageResourceComponentIdCallback(),
               GetIsSponsoredImagesLoadedCallback(),
               GetNtpSponsoredImagesManifestVersionCallback(),
               GetIsSponsoredTilesShownCallback(
                   Profile::FromWebUI(web_ui)->GetPrefs())),
      rewards_service_(GetRewardsServiceForWebUI(web_ui))
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      ,
      logs_handler_(rewards_service_, g_browser_process->local_state())
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
{
  content::WebUIDataSource* source = CreateAndAddWebUIDataSource(
      web_ui, kAdsInternalsHost, kAdsInternalsGenerated,
      IDR_ADS_INTERNALS_HTML);
  source->AddBoolean("logsSupported", rewards_service_ != nullptr);
  source->AddBoolean("verboseLoggingEnabled", IsVerboseLoggingEnabled());
  source->AddBoolean(
      "adsInternalsVerboseModeEnabled",
      base::FeatureList::IsEnabled(crux_ads::kAdsInternalsVerboseModeFeature));
}

AdsInternalsUI::~AdsInternalsUI() = default;

void AdsInternalsUI::BindInterface(
    mojo::PendingReceiver<bat_ads::mojom::AdsInternals> pending_receiver) {
  handler_.BindInterface(std::move(pending_receiver));
}

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
void AdsInternalsUI::BindInterface(
    mojo::PendingReceiver<bat_ads::mojom::AdsInternalsLogs> pending_receiver) {
  logs_handler_.BindInterface(std::move(pending_receiver));
}
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

///////////////////////////////////////////////////////////////////////////////

WEB_UI_CONTROLLER_TYPE_IMPL(AdsInternalsUI)

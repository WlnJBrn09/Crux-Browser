// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/crux_recap/crux_recap_ui.h"

#include <cstdint>

#include "base/feature_list.h"
#include "base/strings/string_number_conversions.h"
#include "base/time/time.h"
#include "crux/browser/crux_stats/first_run_util.h"
#include "crux/browser/resources/crux_recap/grit/crux_recap_generated_map.h"
#include "crux/browser/resources/crux_recap/grit/crux_recap_static_resources.h"
#include "crux/browser/resources/crux_recap/grit/crux_recap_static_resources_map.h"
#include "crux/browser/ui/crux_ui_features.h"
#include "crux/components/crux_perf_predictor/common/pref_names.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "components/grit/crux_components_webui_strings.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/resources/grit/webui_resources.h"
#include "ui/webui/webui_util.h"

namespace {

void AddStats(content::WebUIDataSource* source, PrefService* prefs) {
  // Matches the NTP stats widget, which shows ads + trackers as one number.
  const uint64_t blocked =
      prefs->GetUint64(crux_shields::prefs::kAdsBlocked) +
      prefs->GetUint64(crux_shields::prefs::kTrackersBlocked);
  const uint64_t bandwidth_saved =
      prefs->GetUint64(crux_perf_predictor::prefs::kBandwidthSavedBytes);

  // 64-bit values do not fit loadTimeData integers, so pass as strings.
  source->AddString("adsBlocked", base::NumberToString(blocked));
  source->AddString("bandwidthSavedBytes",
                    base::NumberToString(bandwidth_saved));

  const base::Time first_run =
      crux_stats::GetFirstRunTime(g_browser_process->local_state());
  source->AddString(
      "firstRunTime",
      base::NumberToString(
          first_run.is_null() ? 0 : first_run.InMillisecondsSinceUnixEpoch()));
}

}  // namespace

CruxRecapUI::CruxRecapUI(content::WebUI* web_ui)
    : content::WebUIController(web_ui) {
  Profile* profile = Profile::FromWebUI(web_ui);
  content::WebUIDataSource* source =
      content::WebUIDataSource::CreateAndAdd(profile, kCruxRecapHost);
  webui::SetupWebUIDataSource(source, kCruxRecapGenerated,
                              IDR_CRUX_RECAP_STATIC_CRUX_RECAP_HTML);
  source->AddResourcePaths(kCruxRecapStaticResources);
  // The share card draws this onto a canvas, so it must be same-origin.
  source->AddResourcePath("crux-icon.svg",
                          IDR_CRUX_ICONS_CRUX_ICON_RELEASE_COLOR_SVG);
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::ImgSrc,
      "img-src 'self' chrome://resources blob: data:;");
  source->AddLocalizedStrings(webui::kCruxRecapStrings);
  AddStats(source, profile->GetOriginalProfile()->GetPrefs());
}

CruxRecapUI::~CruxRecapUI() = default;

WEB_UI_CONTROLLER_TYPE_IMPL(CruxRecapUI)

bool CruxRecapUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  return base::FeatureList::IsEnabled(features::kCruxRecap);
}

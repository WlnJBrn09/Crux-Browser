// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/settings/crux_clear_browsing_data_handler.h"

#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/values.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#include "crux/components/crux_ads/core/browser/service/ads_service.h"
#endif

namespace settings {

CruxClearBrowsingDataHandler::CruxClearBrowsingDataHandler(
    content::WebUI* webui,
    Profile* profile)
    : ClearBrowsingDataHandler(webui, profile), profile_(profile) {
  CHECK(profile_);

  pref_change_registrar_.Init(profile_->GetPrefs());
  pref_change_registrar_.Add(
      crux_rewards::prefs::kEnabled,
      base::BindRepeating(
          &CruxClearBrowsingDataHandler::OnRewardsEnabledPreferenceChanged,
          base::Unretained(this)));
}

CruxClearBrowsingDataHandler::~CruxClearBrowsingDataHandler() = default;

void CruxClearBrowsingDataHandler::RegisterMessages() {
  ClearBrowsingDataHandler::RegisterMessages();

  web_ui()->RegisterMessageCallback(
      "getCruxRewardsEnabled",
      base::BindRepeating(
          &CruxClearBrowsingDataHandler::HandleGetCruxRewardsEnabled,
          base::Unretained(this)));
#if BUILDFLAG(ENABLE_CRUX_ADS)
  web_ui()->RegisterMessageCallback(
      "clearCruxAdsData",
      base::BindRepeating(
          &CruxClearBrowsingDataHandler::HandleClearCruxAdsData,
          base::Unretained(this)));
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
}

void CruxClearBrowsingDataHandler::HandleGetCruxRewardsEnabled(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  const bool rewards_enabled =
      profile_->GetPrefs()->GetBoolean(crux_rewards::prefs::kEnabled);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], rewards_enabled);
}

#if BUILDFLAG(ENABLE_CRUX_ADS)
void CruxClearBrowsingDataHandler::HandleClearCruxAdsData(
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  AllowJavascript();

  base::Value callback_id = args[0].Clone();

  auto* const ads_service =
      crux_ads::AdsServiceFactory::GetForProfile(profile_);
  if (!ads_service) {
    OnClearCruxAdsDataComplete(std::move(callback_id), /*success=*/false);
    return;
  }

  ads_service->ClearData(base::BindOnce(
      &CruxClearBrowsingDataHandler::OnClearCruxAdsDataComplete,
      weak_ptr_factory_.GetWeakPtr(), std::move(callback_id)));
}

void CruxClearBrowsingDataHandler::OnClearCruxAdsDataComplete(
    base::Value callback_id,
    bool success) {
  if (!IsJavascriptAllowed()) {
    return;
  }

  ResolveJavascriptCallback(callback_id, base::Value(success));
}
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

void CruxClearBrowsingDataHandler::OnRewardsEnabledPreferenceChanged() {
  if (!IsJavascriptAllowed()) {
    return;
  }

  const bool rewards_enabled =
      profile_->GetPrefs()->GetBoolean(crux_rewards::prefs::kEnabled);
  FireWebUIListener("crux-rewards-enabled-changed",
                    base::Value(rewards_enabled));
}

}  // namespace settings

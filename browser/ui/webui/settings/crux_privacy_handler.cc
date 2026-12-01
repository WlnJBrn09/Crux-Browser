/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_privacy_handler.h"

#include "base/check.h"
#include "base/check_op.h"
#include "base/functional/bind.h"
#include "base/values.h"
#include "crux/browser/crux_origin/crux_origin_service_factory.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/de_amp/common/features.h"
#include "crux/components/debounce/core/common/features.h"
#include "crux/components/google_sign_in_permission/google_sign_in_permission_util.h"
#include "crux/components/p3a/pref_names.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "components/gcm_driver/gcm_buildflags.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_ui.h"
#include "content/public/browser/web_ui_data_source.h"
#include "third_party/blink/public/common/peerconnection/webrtc_ip_handling_policy.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/utils.h"
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_REQUEST_OTR)
#include "crux/components/request_otr/common/features.h"
#endif

#if !BUILDFLAG(USE_GCM_FROM_PLATFORM)
#include "crux/browser/gcm_driver/crux_gcm_channel_status.h"
#endif

#if BUILDFLAG(IS_WIN)
#include "crux/components/windows_recall/windows_recall.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/common/features.h"
#endif

CruxPrivacyHandler::CruxPrivacyHandler() {
  local_state_change_registrar_.Init(g_browser_process->local_state());
  local_state_change_registrar_.Add(
      kStatsReportingEnabled,
      base::BindRepeating(&CruxPrivacyHandler::OnStatsUsagePingEnabledChanged,
                          base::Unretained(this)));
  local_state_change_registrar_.Add(
      p3a::kP3AEnabled,
      base::BindRepeating(&CruxPrivacyHandler::OnP3AEnabledChanged,
                          base::Unretained(this)));
#if BUILDFLAG(IS_WIN)
  if (windows_recall::IsWindowsRecallAvailable()) {
    local_state_change_registrar_.Add(
        windows_recall::prefs::kWindowsRecallDisabled,
        base::BindRepeating(
            &CruxPrivacyHandler::OnWindowsRecallDisabledChanged,
            base::Unretained(this)));
  }
#endif
}

CruxPrivacyHandler::~CruxPrivacyHandler() {
  local_state_change_registrar_.RemoveAll();
}

void CruxPrivacyHandler::RegisterMessages() {
  profile_ = Profile::FromWebUI(web_ui());

  web_ui()->RegisterMessageCallback(
      "setP3AEnabled", base::BindRepeating(&CruxPrivacyHandler::SetP3AEnabled,
                                           base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getP3AEnabled", base::BindRepeating(&CruxPrivacyHandler::GetP3AEnabled,
                                           base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setStatsUsagePingEnabled",
      base::BindRepeating(&CruxPrivacyHandler::SetStatsUsagePingEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "getStatsUsagePingEnabled",
      base::BindRepeating(&CruxPrivacyHandler::GetStatsUsagePingEnabled,
                          base::Unretained(this)));
#if BUILDFLAG(IS_WIN)
  if (windows_recall::IsWindowsRecallAvailable()) {
    web_ui()->RegisterMessageCallback(
        "isWindowsRecallDisabled",
        base::BindRepeating(&CruxPrivacyHandler::GetLocalStateBooleanEnabled,
                            base::Unretained(this),
                            windows_recall::prefs::kWindowsRecallDisabled));
    web_ui()->RegisterMessageCallback(
        "setWindowsRecallDisabled",
        base::BindRepeating(&CruxPrivacyHandler::SetLocalStateBooleanEnabled,
                            base::Unretained(this),
                            windows_recall::prefs::kWindowsRecallDisabled));
  }
#endif
}

// static
void CruxPrivacyHandler::AddLoadTimeData(content::WebUIDataSource* data_source,
                                          Profile* profile) {
#if BUILDFLAG(USE_GCM_FROM_PLATFORM)
  data_source->AddBoolean("pushMessagingEnabledAtStartup", true);
#else
  gcm::CruxGCMChannelStatus* gcm_channel_status =
      gcm::CruxGCMChannelStatus::GetForProfile(profile);

  DCHECK(gcm_channel_status);
  data_source->AddBoolean("pushMessagingEnabledAtStartup",
                          gcm_channel_status->IsGCMEnabled());
#endif
  data_source->AddBoolean(
      "isDeAmpFeatureEnabled",
      base::FeatureList::IsEnabled(de_amp::features::kCruxDeAMP));
  data_source->AddBoolean(
      "isDebounceFeatureEnabled",
      base::FeatureList::IsEnabled(debounce::features::kCruxDebounce));
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  data_source->AddBoolean(
      "isRequestOTRFeatureEnabled",
      base::FeatureList::IsEnabled(request_otr::features::kCruxRequestOTRTab));
#endif

#if BUILDFLAG(ENABLE_PSST)
  auto* crux_origin_service =
      crux_origin::CruxOriginServiceFactory::GetForProfile(profile);
  bool is_managed_by_crux_origin = false;
  if (crux_origin_service) {
    is_managed_by_crux_origin =
        crux_origin_service->IsPolicyControlledByCruxOrigin(
            policy::key::kPsstEnabled);
  }
#endif

  data_source->AddBoolean(
      "isPsstFeatureEnabled",
#if BUILDFLAG(ENABLE_PSST)
      base::FeatureList::IsEnabled(psst::features::kEnablePsst) &&
          !is_managed_by_crux_origin);
#else
      false);
#endif
  data_source->AddBoolean(
      "isGoogleSignInFeatureEnabled",
      google_sign_in_permission::IsGoogleSignInFeatureEnabled());
#if BUILDFLAG(ENABLE_AI_CHAT)
  data_source->AddBoolean(
      "isOpenAIChatFromCruxSearchEnabled",
      ai_chat::IsAIChatEnabled(profile->GetPrefs()) &&
          ai_chat::features::IsOpenAIChatFromCruxSearchEnabled());
#endif
#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  // P3A and usage ping (stats reporting) are disabled for Crux Origin branded
  // builds. Hide their settings unconditionally so they don't briefly appear on
  // first launch before the disabling policy is applied (crux-browser#56166).
  data_source->AddBoolean("isStatsReportingEnabledManaged", true);
  data_source->AddBoolean("isP3AEnabledManaged", true);
#else
  auto* local_state = g_browser_process->local_state();
  data_source->AddBoolean(
      "isStatsReportingEnabledManaged",
      local_state->IsManagedPreference(kStatsReportingEnabled));
  data_source->AddBoolean("isP3AEnabledManaged",
                          local_state->IsManagedPreference(p3a::kP3AEnabled));
#endif

#if BUILDFLAG(IS_WIN)
  {
    data_source->AddBoolean("isWindowsRecallAvailable",
                            windows_recall::IsWindowsRecallAvailable());
    data_source->AddBoolean("windowsRecallDisabledAtStartup",
                            windows_recall::IsWindowsRecallDisabled(
                                g_browser_process->local_state()));
  }
#else
  data_source->AddBoolean("isWindowsRecallAvailable", false);
#endif
}

void CruxPrivacyHandler::SetLocalStateBooleanEnabled(
    const std::string& path,
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);
  if (!args[0].is_bool()) {
    return;
  }

  bool enabled = args[0].GetBool();
  PrefService* local_state = g_browser_process->local_state();
  local_state->SetBoolean(path, enabled);
}

void CruxPrivacyHandler::GetLocalStateBooleanEnabled(
    const std::string& path,
    const base::ListValue& args) {
  CHECK_EQ(args.size(), 1U);

  PrefService* local_state = g_browser_process->local_state();
  bool enabled = local_state->GetBoolean(path);

  AllowJavascript();
  ResolveJavascriptCallback(args[0], base::Value(enabled));
}

void CruxPrivacyHandler::SetStatsUsagePingEnabled(
    const base::ListValue& args) {
  SetLocalStateBooleanEnabled(kStatsReportingEnabled, args);
}

void CruxPrivacyHandler::GetStatsUsagePingEnabled(
    const base::ListValue& args) {
  GetLocalStateBooleanEnabled(kStatsReportingEnabled, args);
}

void CruxPrivacyHandler::OnStatsUsagePingEnabledChanged() {
  if (IsJavascriptAllowed()) {
    PrefService* local_state = g_browser_process->local_state();
    bool user_enabled = local_state->GetBoolean(kStatsReportingEnabled);
    bool is_managed = local_state->IsManagedPreference(kStatsReportingEnabled);

    FireWebUIListener("stats-usage-ping-enabled-changed", user_enabled,
                      is_managed);
  }
}

void CruxPrivacyHandler::SetP3AEnabled(const base::ListValue& args) {
  SetLocalStateBooleanEnabled(p3a::kP3AEnabled, args);
}

void CruxPrivacyHandler::GetP3AEnabled(const base::ListValue& args) {
  GetLocalStateBooleanEnabled(p3a::kP3AEnabled, args);
}

void CruxPrivacyHandler::OnP3AEnabledChanged() {
  if (IsJavascriptAllowed()) {
    PrefService* local_state = g_browser_process->local_state();
    bool user_enabled = local_state->GetBoolean(p3a::kP3AEnabled);
    bool is_managed = local_state->IsManagedPreference(p3a::kP3AEnabled);

    FireWebUIListener("p3a-enabled-changed", user_enabled, is_managed);
  }
}

#if BUILDFLAG(IS_WIN)
void CruxPrivacyHandler::OnWindowsRecallDisabledChanged() {
  CHECK(windows_recall::IsWindowsRecallAvailable());
  if (!IsJavascriptAllowed()) {
    return;
  }
  FireWebUIListener("windows-recall-disabled-changed",
                    base::Value(g_browser_process->local_state()->GetBoolean(
                        windows_recall::prefs::kWindowsRecallDisabled)));
}
#endif

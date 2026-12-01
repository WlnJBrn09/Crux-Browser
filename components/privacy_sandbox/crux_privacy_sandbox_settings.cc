/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/privacy_sandbox/crux_privacy_sandbox_settings.h"

#include "components/content_settings/core/browser/cookie_settings.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/prefs/pref_service.h"
#include "components/privacy_sandbox/privacy_sandbox_prefs.h"

CruxPrivacySandboxSettings::CruxPrivacySandboxSettings(
    HostContentSettingsMap* host_content_settings_map,
    content_settings::CookieSettings* cookie_settings,
    PrefService* pref_service)
    : pref_service_(pref_service) {
  // Register observers for the Privacy Sandbox.
  user_prefs_registrar_.Init(pref_service_);
  user_prefs_registrar_.Add(
      prefs::kPrivacySandboxRelatedWebsiteSetsEnabled,
      base::BindRepeating(
          &CruxPrivacySandboxSettings::OnPrivacySandboxPrefChanged,
          base::Unretained(this)));
}

CruxPrivacySandboxSettings::~CruxPrivacySandboxSettings() = default;

void CruxPrivacySandboxSettings::OnPrivacySandboxPrefChanged() {
  // Make sure that Private Sandbox features remain disabled even if we manually
  // access the Pref service and try to change the preferences from there.
  if (pref_service_->GetBoolean(
          prefs::kPrivacySandboxRelatedWebsiteSetsEnabled)) {
    pref_service_->SetBoolean(prefs::kPrivacySandboxRelatedWebsiteSetsEnabled,
                              false);
  }
}

// PrivacySandboxSettings:

bool CruxPrivacySandboxSettings::IsEventReportingDestinationAttested(
    const url::Origin& destination_origin) const {
  return false;
}

void CruxPrivacySandboxSettings::AddObserver(Observer* observer) {}
void CruxPrivacySandboxSettings::RemoveObserver(Observer* observer) {}

bool CruxPrivacySandboxSettings::AreRelatedWebsiteSetsEnabled() const {
  return false;
}

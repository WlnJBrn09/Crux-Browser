/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_policy/ad_block_only_mode/ad_block_only_mode_policy_manager.h"

#include "base/feature_list.h"
#include "base/no_destructor.h"
#include "crux/components/crux_policy/ad_block_only_mode/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_service.h"

namespace crux_policy {

// static
AdBlockOnlyModePolicyManager* AdBlockOnlyModePolicyManager::GetInstance() {
  static base::NoDestructor<AdBlockOnlyModePolicyManager> instance;
  return instance.get();
}

void AdBlockOnlyModePolicyManager::Init(PrefService* local_state) {
  CHECK(local_state) << "AdBlockOnlyModePolicyManager local state should exist";

  local_state_ = local_state;

  pref_change_registrar_.Init(local_state_);
  pref_change_registrar_.Add(
      crux_shields::prefs::kAdBlockOnlyModeEnabled,
      base::BindRepeating(
          &AdBlockOnlyModePolicyManager::OnAdBlockOnlyModeChanged,
          base::Unretained(this)));

  OnAdBlockOnlyModeChanged();
}

void AdBlockOnlyModePolicyManager::Shutdown() {
  pref_change_registrar_.RemoveAll();
  observers_.Clear();
  local_state_ = nullptr;
}

void AdBlockOnlyModePolicyManager::AddObserver(CruxPolicyObserver* observer) {
  observers_.AddObserver(observer);

  if (local_state_) {
    // Notify the observer to fetch Ad Block Only mode policies.
    observer->OnCruxPoliciesReady();
  }
}

void AdBlockOnlyModePolicyManager::RemoveObserver(
    CruxPolicyObserver* observer) {
  observers_.RemoveObserver(observer);
}

AdBlockOnlyModePolicies AdBlockOnlyModePolicyManager::GetPolicies() const {
  if (!base::FeatureList::IsEnabled(
          crux_shields::features::kAdblockOnlyMode)) {
    return {};
  }

  if (!local_state_ || !local_state_->GetBoolean(
                           crux_shields::prefs::kAdBlockOnlyModeEnabled)) {
    return {};
  }

  return GetPoliciesImpl();
}

AdBlockOnlyModePolicyManager::AdBlockOnlyModePolicyManager() = default;

AdBlockOnlyModePolicyManager::~AdBlockOnlyModePolicyManager() = default;

void AdBlockOnlyModePolicyManager::OnAdBlockOnlyModeChanged() {
  observers_.Notify(&CruxPolicyObserver::OnCruxPoliciesReady);
}

AdBlockOnlyModePolicies AdBlockOnlyModePolicyManager::GetPoliciesImpl() const {
#if BUILDFLAG(ENABLE_AD_BLOCK_ONLY_MODE_POLICIES)
  AdBlockOnlyModePolicies policies;

  // Allow JavaScript globally.
  policies.emplace(policy::key::kDefaultJavaScriptSetting,
                   base::Value(CONTENT_SETTING_ALLOW));

  // Allow all cookies.
  policies.emplace(policy::key::kDefaultCookiesSetting,
                   base::Value(CONTENT_SETTING_ALLOW));

  // Do not block third-party cookies.
  policies.emplace(policy::key::kBlockThirdPartyCookies, base::Value(false));

  // Disable Crux Fingerprinting protection.
  policies.emplace(policy::key::kDefaultCruxFingerprintingV2Setting,
                   base::Value(CONTENT_SETTING_ALLOW));

  // Set `Upgrade connections to HTTPS` to standard mode.
  policies.emplace(policy::key::kDefaultCruxHttpsUpgradeSetting,
                   base::Value(CONTENT_SETTING_ASK));

  // Disable referrer policy capping.
  policies.emplace(policy::key::kDefaultCruxReferrersSetting,
                   base::Value(CONTENT_SETTING_ALLOW));

  // Disable forget first-party storage.
  policies.emplace(policy::key::kDefaultCruxRemember1PStorageSetting,
                   base::Value(CONTENT_SETTING_ALLOW));

  // Set Adblock functionality to `Block ads`.
  policies.emplace(policy::key::kDefaultCruxAdblockSetting,
                   base::Value(CONTENT_SETTING_BLOCK));

  // Disable language fingerprinting reduction.
  policies.emplace(policy::key::kCruxReduceLanguageEnabled,
                   base::Value(false));

  // Disable De-AMP.
  policies.emplace(policy::key::kCruxDeAmpEnabled, base::Value(false));

  // Disable URL debouncing.
  policies.emplace(policy::key::kCruxDebouncingEnabled, base::Value(false));

  // Disable Crux Tracking Query Parameters Filtering.
  policies.emplace(policy::key::kCruxTrackingQueryParametersFilteringEnabled,
                   base::Value(false));

  // Disable Crux Global Privacy Control.
  policies.emplace(policy::key::kCruxGlobalPrivacyControlEnabled,
                   base::Value(false));

  return policies;
#else
  return {};
#endif  // BUILDFLAG(ENABLE_AD_BLOCK_ONLY_MODE_POLICIES)
}

}  // namespace crux_policy

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_policy/crux_profile_policy_provider.h"

#include <utility>

#include "base/values.h"
#include "crux/components/crux_origin/crux_origin_utils.h"
#include "crux/components/crux_policy/ad_block_only_mode/ad_block_only_mode_policy_manager.h"
#include "build/build_config.h"
#include "components/policy/core/common/policy_bundle.h"
#include "components/policy/core/common/policy_map.h"
#include "components/policy/core/common/policy_namespace.h"
#include "components/policy/core/common/policy_service.h"
#include "components/policy/core/common/policy_types.h"

namespace crux_policy {

CruxProfilePolicyProvider::CruxProfilePolicyProvider() = default;
CruxProfilePolicyProvider::~CruxProfilePolicyProvider() = default;

void CruxProfilePolicyProvider::Init(policy::SchemaRegistry* registry) {
  // Call base class Init first
  policy::ConfigurationPolicyProvider::Init(registry);

  // Register as CruxOriginPolicyManager observer.
  // This ensures feature flags and local state are available before policy
  // loading.
  crux_origin_observation_.Observe(
      crux_origin::CruxOriginPolicyManager::GetInstance());

  // Register as AdBlockOnlyModePolicyManager observer.
  ad_block_only_mode_policy_observation_.Observe(
      AdBlockOnlyModePolicyManager::GetInstance());
}

void CruxProfilePolicyProvider::RefreshPolicies(
    policy::PolicyFetchReason reason) {
  policy::PolicyBundle bundle = LoadPolicies();

  // Mark as loaded after successfully loading policies
  first_policies_loaded_ = true;

  UpdatePolicy(std::move(bundle));
}

bool CruxProfilePolicyProvider::IsInitializationComplete(
    policy::PolicyDomain domain) const {
  auto* manager = crux_origin::CruxOriginPolicyManager::GetInstance();
  // Short-circuit when the factory has not been registered in this process.
  // This is the case for upstream unit tests (e.g.
  // `ProfilePolicyConnectorTest`) that build `ProfilePolicyConnector` directly
  // without going through Crux's keyed-service-factory startup -- those tests
  // have no Crux Origin source to wait for, so we report ready and let the
  // upstream `OnPolicyServiceInitialized` signal fire normally.
  if (!manager->IsExpectedToBeInitialized()) {
    return true;
  }
  // We observe both `CruxOriginPolicyManager` and
  // `AdBlockOnlyModePolicyManager` but they initialise on different schedules:
  // `AdBlockOnlyModePolicyManager` is initialised synchronously at process
  // start while `CruxOriginPolicyManager` is initialised lazily during
  // profile keyed-service build. The first `RefreshPolicies` triggered by
  // AdBlockOnlyMode's `OnCruxPoliciesReady` produces a bundle without Crux
  // Origin policies and would otherwise flip `first_policies_loaded_` to true
  // prematurely. Gate on Crux Origin's `IsInitialized()` so consumers don't
  // observe an empty managed pref store before Crux Origin policies (e.g.
  // `CruxRewardsDisabled`) have been merged.
  return first_policies_loaded_ && manager->IsInitialized();
}

bool CruxProfilePolicyProvider::IsFirstPolicyLoadComplete(
    policy::PolicyDomain domain) const {
  return first_policies_loaded_;
}

void CruxProfilePolicyProvider::OnCruxPoliciesReady() {
  policies_ready_ = true;

  // Once we have Crux policies and a profile ID trigger Refresh policies
  if (!profile_id_.empty()) {
    // `OnCruxPoliciesReady()` can be called multiple times, so we need to
    // choose the appropriate reason for the policies refresh basing on the
    // first policies load complete state.
    RefreshPolicies(first_policies_loaded_
                        ? policy::PolicyFetchReason::kUserRequest
                        : policy::PolicyFetchReason::kBrowserStart);
  }
}

policy::PolicyBundle CruxProfilePolicyProvider::LoadPolicies() {
  policy::PolicyBundle bundle;

  if (crux_origin::IsCruxOriginPurchased()) {
    LoadCruxOriginPolicies(bundle);
  }

  MaybeLoadAdBlockOnlyModePolicies(bundle);

  return bundle;
}

std::unique_ptr<policy::ConfigurationPolicyProvider>
CreateCruxProfilePolicyProvider() {
  return std::make_unique<CruxProfilePolicyProvider>();
}

void CruxProfilePolicyProvider::LoadCruxOriginPolicies(
    policy::PolicyBundle& bundle) {
  // Only process if we have a profile ID
  if (profile_id_.empty()) {
    return;  // No profile context yet
  }

  auto* crux_origin_policy_manager =
      crux_origin::CruxOriginPolicyManager::GetInstance();
  if (!crux_origin_policy_manager->IsInitialized()) {
    return;  // CruxOriginPolicyManager is not initialized yet
  }

  // Create policy map for Chrome domain
  policy::PolicyMap& bundle_policy_map = bundle.Get(
      policy::PolicyNamespace(policy::POLICY_DOMAIN_CHROME, std::string()));

  // Get all profile policies
  const auto policy_values =
      crux_origin_policy_manager->GetAllProfilePolicies(profile_id_);
  for (const auto& [policy_key, enabled] : policy_values) {
    LoadCruxOriginPolicy(bundle_policy_map, policy_key, enabled);
  }
}

void CruxProfilePolicyProvider::LoadCruxOriginPolicy(
    policy::PolicyMap& bundle_policy_map,
    std::string_view policy_key,
    bool enabled) {
  // Set the policy - the ConfigurationPolicyPrefStore will handle
  // converting this to the appropriate profile preference
  bundle_policy_map.Set(std::string(policy_key), policy::POLICY_LEVEL_MANDATORY,
                        policy::POLICY_SCOPE_USER, policy::POLICY_SOURCE_CRUX,
                        base::Value(enabled), nullptr);
}

void CruxProfilePolicyProvider::MaybeLoadAdBlockOnlyModePolicies(
    policy::PolicyBundle& bundle) {
  auto ad_block_only_mode_policies =
      AdBlockOnlyModePolicyManager::GetInstance()->GetPolicies();
  // Ad Block Only mode policies can be empty if the feature is disabled or
  // the Ad Block Only mode is not enabled.
  if (ad_block_only_mode_policies.empty()) {
    return;
  }

  policy::PolicyMap& bundle_policy_map = bundle.Get(
      policy::PolicyNamespace(policy::POLICY_DOMAIN_CHROME, std::string()));

  for (auto& [policy_key, value] : ad_block_only_mode_policies) {
    bundle_policy_map.Set(
        std::string(policy_key), policy::POLICY_LEVEL_MANDATORY,
        policy::POLICY_SCOPE_USER, policy::POLICY_SOURCE_CRUX,
        std::move(value), nullptr);
  }
}

void CruxProfilePolicyProvider::OnProfilePolicyChanged(
    std::string_view policy_key,
    std::string_view profile_id) {
  // Only update if this change is for our profile
  if (!profile_id_.empty() && profile_id == profile_id_) {
    RefreshPolicies(policy::PolicyFetchReason::kUserRequest);
  }
}

void CruxProfilePolicyProvider::SetProfileID(const std::string& profile_id) {
  profile_id_ = profile_id;

  // If policies are ready already and we now have a profile_Id, refresh the
  // policies
  if (policies_ready_) {
    RefreshPolicies(policy::PolicyFetchReason::kBrowserStart);
  }
}

}  // namespace crux_policy

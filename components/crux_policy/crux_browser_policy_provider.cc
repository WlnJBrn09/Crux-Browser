/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_policy/crux_browser_policy_provider.h"

#include <utility>

#include "base/values.h"
#include "crux/components/crux_origin/crux_origin_utils.h"
#include "components/policy/core/common/policy_bundle.h"
#include "components/policy/core/common/policy_map.h"
#include "components/policy/core/common/policy_namespace.h"
#include "components/policy/core/common/policy_types.h"

namespace crux_policy {

CruxBrowserPolicyProvider::CruxBrowserPolicyProvider() = default;

CruxBrowserPolicyProvider::~CruxBrowserPolicyProvider() = default;

void CruxBrowserPolicyProvider::Init(policy::SchemaRegistry* registry) {
  // Call base class Init first
  policy::ConfigurationPolicyProvider::Init(registry);

  // Register as CruxOriginPolicyManager observer.
  // This ensures feature flags and local state are available before policy
  // loading.
  policy_manager_observation_.Observe(
      crux_origin::CruxOriginPolicyManager::GetInstance());
}

void CruxBrowserPolicyProvider::RefreshPolicies(
    policy::PolicyFetchReason reason) {
  policy::PolicyBundle bundle = LoadPolicies();

  // Mark as loaded after successfully loading policies
  first_policies_loaded_ = true;

  UpdatePolicy(std::move(bundle));
}

bool CruxBrowserPolicyProvider::IsFirstPolicyLoadComplete(
    policy::PolicyDomain domain) const {
  return first_policies_loaded_;
}

void CruxBrowserPolicyProvider::OnCruxPoliciesReady() {
  // Now that Crux policies are ready, trigger policy loading for the
  // first time.
  RefreshPolicies(policy::PolicyFetchReason::kBrowserStart);
}

void CruxBrowserPolicyProvider::OnBrowserPolicyChanged(
    std::string_view policy_key) {
  RefreshPolicies(policy::PolicyFetchReason::kUserRequest);
}

policy::PolicyBundle CruxBrowserPolicyProvider::LoadPolicies() {
  policy::PolicyBundle bundle;

  if (crux_origin::IsCruxOriginPurchased()) {
    LoadCruxOriginPolicies(bundle);
  }

  return bundle;
}

std::unique_ptr<policy::ConfigurationPolicyProvider>
CreateCruxBrowserPolicyProvider() {
  return std::make_unique<CruxBrowserPolicyProvider>();
}

void CruxBrowserPolicyProvider::LoadCruxOriginPolicies(
    policy::PolicyBundle& bundle) {
  // Create policy map for Chrome domain
  policy::PolicyMap& bundle_policy_map = bundle.Get(
      policy::PolicyNamespace(policy::POLICY_DOMAIN_CHROME, std::string()));

  // Get all browser policies
  const auto policy_values =
      crux_origin::CruxOriginPolicyManager::GetInstance()
          ->GetAllBrowserPolicies();
  for (const auto& [policy_key, enabled] : policy_values) {
    LoadCruxOriginPolicy(bundle_policy_map, policy_key, enabled);
  }
}

void CruxBrowserPolicyProvider::LoadCruxOriginPolicy(
    policy::PolicyMap& bundle_policy_map,
    std::string_view policy_key,
    bool enabled) {
  // Set the policy - the ConfigurationPolicyPrefStore will handle
  // converting this to the appropriate local state preference
  bundle_policy_map.Set(std::string(policy_key), policy::POLICY_LEVEL_MANDATORY,
                        policy::POLICY_SCOPE_USER, policy::POLICY_SOURCE_CRUX,
                        base::Value(enabled), nullptr);
}

}  // namespace crux_policy

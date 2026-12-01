/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_POLICY_CRUX_BROWSER_POLICY_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_POLICY_CRUX_BROWSER_POLICY_PROVIDER_H_

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_policy/crux_policy_observer.h"
#include "components/policy/core/common/configuration_policy_provider.h"

namespace crux_policy {

// Browser-level policy provider for global scope preferences.
// This provider handles policies that affect global preferences
// and is registered with the BrowserPolicyConnector for machine-wide policy
// management.
class CruxBrowserPolicyProvider : public policy::ConfigurationPolicyProvider,
                                   public CruxPolicyObserver {
 public:
  CruxBrowserPolicyProvider();
  ~CruxBrowserPolicyProvider() override;

  CruxBrowserPolicyProvider(const CruxBrowserPolicyProvider&) = delete;
  CruxBrowserPolicyProvider& operator=(const CruxBrowserPolicyProvider&) =
      delete;

  // ConfigurationPolicyProvider implementation.
  void Init(policy::SchemaRegistry* registry) override;
  void RefreshPolicies(policy::PolicyFetchReason reason) override;
  bool IsFirstPolicyLoadComplete(policy::PolicyDomain domain) const override;

  // CruxPolicyObserver implementation.
  void OnCruxPoliciesReady() override;
  void OnBrowserPolicyChanged(std::string_view policy_key) override;

 private:
  // Loads policies for browser scope preferences only.
  policy::PolicyBundle LoadPolicies();

  // Helper to set CruxOrigin policy for a specific preference
  void LoadCruxOriginPolicies(policy::PolicyBundle& bundle);
  void LoadCruxOriginPolicy(policy::PolicyMap& policy_map,
                             std::string_view policy_key,
                             bool enabled);

  bool first_policies_loaded_ = false;

  base::ScopedObservation<crux_origin::CruxOriginPolicyManager,
                          CruxPolicyObserver>
      policy_manager_observation_{this};

  base::WeakPtrFactory<CruxBrowserPolicyProvider> weak_factory_{this};
};

}  // namespace crux_policy

#endif  // CRUX_COMPONENTS_CRUX_POLICY_CRUX_BROWSER_POLICY_PROVIDER_H_

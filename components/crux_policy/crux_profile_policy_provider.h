/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_POLICY_CRUX_PROFILE_POLICY_PROVIDER_H_
#define CRUX_COMPONENTS_CRUX_POLICY_CRUX_PROFILE_POLICY_PROVIDER_H_

#include "base/containers/flat_set.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "base/values.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_policy/ad_block_only_mode/ad_block_only_mode_policy_manager.h"
#include "crux/components/crux_policy/crux_policy_observer.h"
#include "components/policy/core/common/configuration_policy_provider.h"

namespace crux_policy {

// Policy provider for profile level policies.
// Note: When this is created, the profile is not yet initialized.
class CruxProfilePolicyProvider : public policy::ConfigurationPolicyProvider,
                                   public CruxPolicyObserver {
 public:
  CruxProfilePolicyProvider();
  ~CruxProfilePolicyProvider() override;

  CruxProfilePolicyProvider(const CruxProfilePolicyProvider&) = delete;
  CruxProfilePolicyProvider& operator=(const CruxProfilePolicyProvider&) =
      delete;

  // ConfigurationPolicyProvider implementation.
  void Init(policy::SchemaRegistry* registry) override;
  void RefreshPolicies(policy::PolicyFetchReason reason) override;
  bool IsInitializationComplete(policy::PolicyDomain domain) const override;
  bool IsFirstPolicyLoadComplete(policy::PolicyDomain domain) const override;

  // CruxPolicyObserver implementation.
  void OnCruxPoliciesReady() override;
  void OnProfilePolicyChanged(std::string_view policy_key,
                              std::string_view profile_id) override;
  void SetProfileID(const std::string& profile_id);

 private:
  policy::PolicyBundle LoadPolicies();

  // Helper to load CruxOrigin profile policies
  void LoadCruxOriginPolicies(policy::PolicyBundle& bundle);
  void LoadCruxOriginPolicy(policy::PolicyMap& bundle_policy_map,
                             std::string_view policy_key,
                             bool enabled);

  void MaybeLoadAdBlockOnlyModePolicies(policy::PolicyBundle& bundle);

  bool first_policies_loaded_ = false;
  bool policies_ready_ = false;
  std::string profile_id_;

  base::ScopedObservation<crux_origin::CruxOriginPolicyManager,
                          CruxPolicyObserver>
      crux_origin_observation_{this};

  base::ScopedObservation<AdBlockOnlyModePolicyManager, CruxPolicyObserver>
      ad_block_only_mode_policy_observation_{this};

  base::WeakPtrFactory<CruxProfilePolicyProvider> weak_factory_{this};
};

}  // namespace crux_policy

#endif  // CRUX_COMPONENTS_CRUX_POLICY_CRUX_PROFILE_POLICY_PROVIDER_H_

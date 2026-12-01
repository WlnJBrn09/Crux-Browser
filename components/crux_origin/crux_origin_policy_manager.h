/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_MANAGER_H_
#define CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_MANAGER_H_

#include <optional>

#include "base/containers/flat_map.h"
#include "base/memory/raw_ptr.h"
#include "base/observer_list.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_policy/crux_policy_observer.h"

class PrefService;

namespace base {
template <typename T>
class NoDestructor;
}
namespace crux_origin {

using PoliciesEnabledMap = base::flat_map<std::string, bool>;

// Singleton that holds CruxOrigin preference definitions and manages
// access to policy values from local state. This completely abstracts away
// the local state management from policy providers.
class CruxOriginPolicyManager {
 public:
  static CruxOriginPolicyManager* GetInstance();

  // Initialize with pref definitions mappings from browser layer and local
  // state
  void Init(CruxOriginPolicyMap&& browser_policy_definitions,
            CruxOriginPolicyMap&& profile_policy_definitions,
            PrefService* local_state);

  // Add/remove observers for policy readiness notifications
  void AddObserver(crux_policy::CruxPolicyObserver* observer);
  void RemoveObserver(crux_policy::CruxPolicyObserver* observer);

  // Get policy value for a specific policy
  std::optional<bool> GetPolicyValue(
      std::string_view policy_key,
      std::optional<std::string_view> profile_id = std::nullopt) const;

  // Get browser-level policy key-value pairs (policy values from local state or
  // defaults)
  PoliciesEnabledMap GetAllBrowserPolicies() const;

  // Get profile-level policy key-value pairs for a specific profile (policy
  // values from local state or defaults)
  PoliciesEnabledMap GetAllProfilePolicies(std::string_view profile_id) const;

  // Set a policy value in local state
  void SetPolicyValue(
      std::string_view policy_key,
      bool value,
      std::optional<std::string_view> profile_id = std::nullopt);

  // Determines if the policy is a browser-level policy
  bool IsBrowserPolicy(std::string_view policy_key) const;

  // Determines if the policy is a profile-level policy
  bool IsProfilePolicy(std::string_view policy_key) const;

  // Check if the singleton has been initialized
  bool IsInitialized() const;

  // Declares that `Init()` is expected to be called later in this process.
  // Consumers gated on this manager use it to distinguish production startup
  // (where lazy `Init()` will eventually run, so they should wait) from test
  // contexts that never bootstrap us (where there is nothing to wait for).
  void SetExpectedToBeInitialized();
  bool IsExpectedToBeInitialized() const;

  // Set/get the purchase state. When the purchase state changes,
  // observers are notified to refresh policies. Only true is persisted.
  void SetPurchased(bool purchased);
  bool IsPurchased() const;

  // Helper function to get policy info from policy definitions
  const CruxOriginPolicyInfo* GetPolicyInfo(std::string_view policy_key) const;

  // Shutdown the policy manager, clearing state and observers
  void Shutdown();

  CruxOriginPolicyManager(const CruxOriginPolicyManager&) = delete;
  CruxOriginPolicyManager& operator=(const CruxOriginPolicyManager&) = delete;

 private:
  friend base::NoDestructor<CruxOriginPolicyManager>;
  friend class CruxOriginPolicyManagerTest;

  CruxOriginPolicyManager();
  ~CruxOriginPolicyManager();

  // Internal helper to get policy value with policy key and default value
  bool GetPolicyValueInternal(std::string_view policy_key,
                              bool default_value,
                              const base::DictValue& policies_dict,
                              std::optional<std::string_view> profile_id) const;

  bool initialized_ = false;
  bool expected_to_be_initialized_ = false;
  bool is_purchased_ = false;
  CruxOriginPolicyMap browser_policy_definitions_;
  CruxOriginPolicyMap profile_policy_definitions_;
  raw_ptr<PrefService> local_state_ = nullptr;
  base::ObserverList<crux_policy::CruxPolicyObserver> observers_;
};

}  // namespace crux_origin

#endif  // CRUX_COMPONENTS_CRUX_ORIGIN_CRUX_ORIGIN_POLICY_MANAGER_H_

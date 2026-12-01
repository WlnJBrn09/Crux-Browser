/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_origin/crux_origin_service_factory.h"

#include "base/containers/map_util.h"
#include "crux/browser/policy/crux_simple_policy_map.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/p3a/pref_names.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "chrome/test/base/testing_profile_manager.h"
#include "components/policy/core/common/policy_details.h"
#include "components/policy/policy_constants.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/components/tor/pref_names.h"
#endif

namespace crux_origin {

TEST(CruxOriginServiceFactoryTest,
     GetBrowserPolicyDefinitions_ContainsExpectedBrowserPolicies) {
  auto browser_policy_definitions =
      CruxOriginServiceFactory::GetBrowserPolicyDefinitions();

  // Test that P3A policy is correctly built (browser-level)
  const auto* p3a_info = base::FindOrNull(browser_policy_definitions,
                                          policy::key::kCruxP3AEnabled);
  ASSERT_NE(p3a_info, nullptr);
  EXPECT_EQ(p3a_info->pref_name, p3a::kP3AEnabled);
  EXPECT_EQ(p3a_info->default_value, false);
  EXPECT_EQ(p3a_info->user_settable, true);
  EXPECT_EQ(p3a_info->crux_origin_pref_key, p3a::kP3AEnabled);

  // Test that Stats reporting policy is correctly built (browser-level)
  const auto* stats_info = base::FindOrNull(
      browser_policy_definitions, policy::key::kCruxStatsPingEnabled);
  ASSERT_NE(stats_info, nullptr);
  EXPECT_EQ(stats_info->pref_name, kStatsReportingEnabled);
  EXPECT_EQ(stats_info->default_value, false);
  EXPECT_EQ(stats_info->user_settable, true);
  EXPECT_EQ(stats_info->crux_origin_pref_key, kStatsReportingEnabled);

#if BUILDFLAG(ENABLE_TOR)
  // Test that Tor disabled policy is correctly built (browser-level)
  const auto* tor_info =
      base::FindOrNull(browser_policy_definitions, policy::key::kTorDisabled);
  ASSERT_NE(tor_info, nullptr);
  EXPECT_EQ(tor_info->pref_name, tor::prefs::kTorDisabled);
  EXPECT_EQ(tor_info->default_value,
            true);  // This is a "disabled" pref, so default is true
  EXPECT_EQ(tor_info->user_settable, false);
  EXPECT_EQ(tor_info->crux_origin_pref_key, tor::prefs::kTorDisabled);
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // Test that profile-level policies are NOT in browser definitions
  EXPECT_FALSE(
      browser_policy_definitions.contains(policy::key::kCruxRewardsDisabled))
      << "Profile-level policy should not be in browser definitions";
#endif
}

TEST(CruxOriginServiceFactoryTest,
     GetProfilePolicyDefinitions_ContainsExpectedProfilePolicies) {
  auto profile_policy_definitions =
      CruxOriginServiceFactory::GetProfilePolicyDefinitions();

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  // Test that Crux Rewards disabled policy is correctly built (profile-level)
  const auto* rewards_info = base::FindOrNull(
      profile_policy_definitions, policy::key::kCruxRewardsDisabled);
  ASSERT_NE(rewards_info, nullptr);
  EXPECT_EQ(rewards_info->pref_name, crux_rewards::prefs::kDisabledByPolicy);
  EXPECT_EQ(rewards_info->default_value,
            true);  // This is a "disabled" pref, so default is true
  EXPECT_EQ(rewards_info->user_settable, false);
  EXPECT_EQ(rewards_info->crux_origin_pref_key,
            crux_rewards::prefs::kDisabledByPolicy);
#endif

  // Test that browser-level policies are NOT in profile definitions
  EXPECT_FALSE(
      profile_policy_definitions.contains(policy::key::kCruxP3AEnabled))
      << "Browser-level policy should not be in profile definitions";
  EXPECT_FALSE(
      profile_policy_definitions.contains(policy::key::kCruxStatsPingEnabled))
      << "Browser-level policy should not be in profile definitions";
}

TEST(CruxOriginServiceFactoryTest,
     GetBrowserPolicyDefinitions_ExcludesPoliciesNotInMetadata) {
  auto policy_definitions =
      CruxOriginServiceFactory::GetBrowserPolicyDefinitions();

  // Test that policies in kCruxSimplePolicyMap but NOT in kCruxOriginMetadata
  // are excluded kCruxShieldsDisabledForUrls is in kCruxSimplePolicyMap but
  // not in kCruxOriginMetadata
  EXPECT_FALSE(
      policy_definitions.contains(policy::key::kCruxShieldsDisabledForUrls))
      << "kManagedCruxShieldsDisabledForUrls should not be in policy "
         "definitions";

  // kCruxShieldsEnabledForUrls is also in kCruxSimplePolicyMap but not in
  // kCruxOriginMetadata
  EXPECT_FALSE(
      policy_definitions.contains(policy::key::kCruxShieldsEnabledForUrls))
      << "kManagedCruxShieldsEnabledForUrls should not be in policy "
         "definitions";
}

TEST(CruxOriginServiceFactoryTest,
     GetPolicyDefinitions_OnlyContainsMetadataPolicies) {
  auto browser_policy_definitions =
      CruxOriginServiceFactory::GetBrowserPolicyDefinitions();
  auto profile_policy_definitions =
      CruxOriginServiceFactory::GetProfilePolicyDefinitions();

  // Test browser policy definitions
  for (const auto& [policy_key, policy_info] : browser_policy_definitions) {
    EXPECT_FALSE(policy_key.empty())
        << "Browser policy key should not be empty";
    EXPECT_FALSE(policy_info.pref_name.empty())
        << "Browser policy info pref name should not be empty";
    EXPECT_FALSE(policy_info.crux_origin_pref_key.empty())
        << "Browser CruxOrigin pref key should not be empty";
    EXPECT_EQ(policy_info.crux_origin_pref_key, policy_info.pref_name);
  }

  // Test profile policy definitions
  for (const auto& [policy_key, policy_info] : profile_policy_definitions) {
    EXPECT_FALSE(policy_key.empty())
        << "Profile policy key should not be empty";
    EXPECT_FALSE(policy_info.pref_name.empty())
        << "Profile policy info pref name should not be empty";
    EXPECT_FALSE(policy_info.crux_origin_pref_key.empty())
        << "Profile CruxOrigin pref key should not be empty";
    EXPECT_EQ(policy_info.crux_origin_pref_key, policy_info.pref_name);
  }

  // Verify that we have browser-level policies (P3A, Stats are always
  // available)
  EXPECT_GE(browser_policy_definitions.size(), 2u)
      << "Should have at least P3A and Stats browser policies";

  // Verify that we have profile-level policies. On Crux Origin builds the
  // features that contribute profile policies (Rewards, Wallet, Wayback, etc.)
  // are all compiled out, so the intersection is legitimately empty there.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  EXPECT_GT(profile_policy_definitions.size(), 0u)
      << "Should have at least some profile policies";
#endif
}

// Verifies that every policy claimed by Crux Origin is actually enforceable
// on the current build platform — i.e. its YAML lists the platform under
// `supported_on:`, not `future_on:`.
//
// Future policies are dropped by `IsBlockedFuturePolicy`
// (configuration_policy_handler_list.cc) on Stable and Beta channels, so a
// future policy claimed by Crux Origin silently fails to manage its pref for
// end users — even though debug/Nightly builds (where future policies are
// allowed) make it look like it works. Direct admin policy via
// `kCruxSimplePolicyMap` is allowed to be future on a given platform; this
// invariant is specifically about Crux Origin's user-facing toggles.
TEST(CruxOriginServiceFactoryTest, OriginPolicies_NotFutureOnThisPlatform) {
  auto check = [](const CruxOriginPolicyMap& definitions) {
    for (const auto& [policy_key, info] : definitions) {
      const policy::PolicyDetails* details =
          policy::GetChromePolicyDetails(policy_key);
      ASSERT_NE(details, nullptr)
          << "Unknown policy in Crux Origin definitions: " << policy_key;
      EXPECT_FALSE(details->is_future)
          << policy_key
          << " is in Crux Origin metadata but its YAML lists the current "
             "build platform under future_on:. On Stable/Beta channels the "
             "policy is dropped by IsBlockedFuturePolicy before reaching the "
             "SimplePolicyHandler, so when an Origin user toggles this "
             "feature the pref never becomes managed. To fix, pick one:\n"
             "\n"
             "  (a) If the platform's runtime support is shipped, move it "
             "from future_on: to supported_on: in the policy YAML at\n"
             "      crux/components/policy/resources/templates/"
             "policy_definitions/CruxSoftware/"
          << policy_key
          << ".yaml\n"
             "      (e.g. add `- android:<milestone>-` to supported_on:, "
             "drop the future_on: block).\n"
             "\n"
             "  (b) If the platform's runtime support is NOT shipped, "
             "remove (or platform-gate) this policy's entry in the matching "
             "metadata map (kCruxOriginBrowserMetadata or "
             "kCruxOriginProfileMetadata) at\n"
             "      crux/browser/crux_origin/"
             "crux_origin_service_factory.cc\n"
             "      so that Crux Origin no longer claims to enforce this "
             "policy on the current platform.\n"
             "\n"
             "Either fix makes the YAML, the Crux Origin metadata, and the "
             "runtime tell a consistent story.";
    }
  };
  check(CruxOriginServiceFactory::GetBrowserPolicyDefinitions());
  check(CruxOriginServiceFactory::GetProfilePolicyDefinitions());
}

// Test fixture for profile-related tests
class CruxOriginServiceFactoryProfileTest : public ::testing::Test {
 protected:
  void SetUp() override { ASSERT_TRUE(profile_manager_.SetUp()); }

  content::BrowserTaskEnvironment task_environment_;
  TestingProfileManager profile_manager_{TestingBrowserProcess::GetGlobal()};
};

TEST_F(CruxOriginServiceFactoryProfileTest, NoServiceForGuestProfile) {
  // Create a guest profile
  auto* guest_profile = profile_manager_.CreateGuestProfile();
  ASSERT_NE(guest_profile, nullptr);

  // Verify that CruxOriginService is not created for guest profiles
  auto* service = CruxOriginServiceFactory::GetForProfile(guest_profile);
  EXPECT_EQ(service, nullptr);
}

// Every pref that Crux Origin claims as a profile policy must be registered
// on a real profile. Crux Origin shows its settings toggles (and writes these
// prefs via SetPolicyValue) gated only on build flags, so a pref registered
// solely behind a runtime feature flag would hit an unregistered-pref
// NOTREACHED when toggled with the feature off. Registering these prefs
// unconditionally in crux::RegisterProfilePrefs keeps them in sync.
TEST_F(CruxOriginServiceFactoryProfileTest, ProfilePolicyPrefsAreRegistered) {
  auto* profile = profile_manager_.CreateTestingProfile("test");
  auto* prefs = profile->GetPrefs();

  for (const auto& [policy_key, info] :
       CruxOriginServiceFactory::GetProfilePolicyDefinitions()) {
    EXPECT_NE(prefs->FindPreference(info.pref_name), nullptr)
        << "Profile policy " << policy_key << " references pref "
        << info.pref_name
        << " which is not registered. Register it unconditionally in "
           "crux::RegisterProfilePrefs (crux/browser/crux_profile_prefs.cc) "
           "so it exists regardless of any runtime feature flag.";
  }
}

}  // namespace crux_origin

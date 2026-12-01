/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_origin/crux_origin_settings_handler_impl.h"

#include <memory>
#include <optional>
#include <utility>

#include "base/test/run_until.h"
#include "base/test/scoped_feature_list.h"
#include "base/test/task_environment.h"
#include "base/test/test_future.h"
#include "crux/components/crux_origin/crux_origin_policy_info.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_origin/crux_origin_service.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_origin/features.h"
#include "crux/components/crux_origin/pref_names.h"
#include "crux/components/skus/browser/test/fake_skus_service.h"
#include "build/build_config.h"
#include "components/policy/core/common/mock_policy_service.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_origin {

using skus::FakeSkusService;

// Minimal delegate for tests that don't need SKU connectivity.
class NullDelegate : public CruxOriginService::Delegate {
 public:
  void OpenOriginSettings() override {}
  mojo::PendingRemote<skus::mojom::SkusService> GetSkusService() override {
    return {};
  }
};

// Delegate backed by a FakeSkusService.
class SkusTestDelegate : public CruxOriginService::Delegate {
 public:
  explicit SkusTestDelegate(skus::FakeSkusService* fake_skus)
      : fake_skus_(fake_skus) {}
  void OpenOriginSettings() override {}
  mojo::PendingRemote<skus::mojom::SkusService> GetSkusService() override {
    return fake_skus_->MakeRemote();
  }

 private:
  raw_ptr<skus::FakeSkusService> fake_skus_;
};

// Test constants
constexpr char kTestProfileId[] = "test-profile-id";
constexpr char kTestBrowserPrefName[] = "test.browser.pref";
constexpr char kTestProfilePrefName[] = "test.profile.pref";
// Policy keys (generated from pref names)
constexpr char kTestBrowserPolicyKey[] = "test.browser.pref.policy";
constexpr char kTestProfilePolicyKey[] = "test.profile.pref.policy";
constexpr char kUnknownPolicyKey[] = "unknown.pref.policy";

class CruxOriginHandlerTest : public testing::Test {
 public:
  CruxOriginHandlerTest() = default;
  ~CruxOriginHandlerTest() override = default;

  void SetUp() override {
    // Enable the CruxOrigin feature for tests
    feature_list_.InitAndEnableFeature(features::kCruxOrigin);

    // Register the CruxOrigin policies dictionary pref in local_state
    local_state_.registry()->RegisterDictionaryPref(kCruxOriginPolicies);
    local_state_.registry()->RegisterBooleanPref(kOriginPurchaseValidated,
                                                 false);
    local_state_.registry()->RegisterBooleanPref(kOriginPoliciesWereEnforced,
                                                 false);
#if BUILDFLAG(IS_LINUX)
    local_state_.registry()->RegisterBooleanPref(kOriginFreeTierAccepted,
                                                 false);
#endif

    // Register test browser preferences in local_state
    local_state_.registry()->RegisterBooleanPref(kTestBrowserPrefName, false);

    // Register test profile preferences in profile_prefs
    profile_prefs_.registry()->RegisterBooleanPref(kTestProfilePrefName, true);

    // Create test policies
    auto browser_policies = CreateBrowserTestPolicies();
    auto profile_policies = CreateProfileTestPolicies();

    // Initialize the policy manager
    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Init(std::move(browser_policies), std::move(profile_policies),
                  &local_state_);
    // Set purchased state so IsCruxOriginPurchased() returns true when the
    // feature flag is enabled.
    manager->SetPurchased(true);
    local_state_.SetBoolean(kOriginPoliciesWereEnforced, true);

    // Create the service with both policy services
    service_ = std::make_unique<CruxOriginService>(
        &local_state_, &profile_prefs_, kTestProfileId, &mock_policy_service_,
        &mock_policy_service_, std::make_unique<NullDelegate>());

    // Create the handler
    handler_ = std::make_unique<CruxOriginSettingsHandlerImpl>(service_.get());
  }

  void TearDown() override {
    handler_.reset();
    service_.reset();
    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Shutdown();
  }

 protected:
  void CreateTestPolicy(CruxOriginPolicyMap& policies,
                        const std::string& pref_name,
                        bool default_value,
                        bool user_settable) {
    std::string policy_key = base::StrCat({pref_name, ".policy"});
    policies.emplace(
        policy_key,
        CruxOriginPolicyInfo(pref_name, default_value, user_settable,
                              base::StrCat({pref_name, ".crux_origin_key"})));
  }

  CruxOriginPolicyMap CreateBrowserTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestBrowserPrefName, false, true);
    return test_policies;
  }

  CruxOriginPolicyMap CreateProfileTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestProfilePrefName, true, true);
    return test_policies;
  }

  base::test::TaskEnvironment task_environment_;
  base::test::ScopedFeatureList feature_list_;
  TestingPrefServiceSimple local_state_;
  TestingPrefServiceSimple profile_prefs_;
  policy::MockPolicyService mock_policy_service_;
  std::unique_ptr<CruxOriginService> service_;
  std::unique_ptr<CruxOriginSettingsHandlerImpl> handler_;
};

// In branded builds, IsCruxOriginUser unconditionally returns true.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxOriginHandlerTest,
       IsCruxOriginUser_FeatureEnabled_NoSkus_ReturnsFalse) {
  // Reset purchase state - without a SKU service and no prior purchase,
  // the user should not be considered a CruxOrigin user.
  CruxOriginPolicyManager::GetInstance()->SetPurchased(false);
  local_state_.ClearPref(kOriginPurchaseValidated);

  base::test::TestFuture<bool> result;
  handler_->IsCruxOriginUser(result.GetCallback());
  EXPECT_FALSE(result.Get());
}
#endif

TEST_F(CruxOriginHandlerTest,
       IsPolicyControlledByCruxOrigin_KnownPref_ReturnsTrue) {
  // Set up mock to return a PolicyMap with the test policy
  policy::PolicyMap policy_map;
  policy_map.Set(kTestBrowserPolicyKey, policy::POLICY_LEVEL_MANDATORY,
                 policy::POLICY_SCOPE_USER, policy::POLICY_SOURCE_CRUX,
                 base::Value(true), nullptr);

  EXPECT_CALL(mock_policy_service_, GetPolicies(testing::_))
      .WillRepeatedly(testing::ReturnRef(policy_map));

  base::test::TestFuture<bool> result;
  handler_->IsPolicyControlledByCruxOrigin(kTestBrowserPolicyKey,
                                            result.GetCallback());
  EXPECT_TRUE(result.Get());
}

TEST_F(CruxOriginHandlerTest,
       IsPolicyControlledByCruxOrigin_UnknownPref_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->IsPolicyControlledByCruxOrigin(kUnknownPolicyKey,
                                            result.GetCallback());
  EXPECT_FALSE(result.Get());
}

TEST_F(CruxOriginHandlerTest, GetPolicyValue_KnownPref_ReturnsValue) {
  // First set a value
  service_->SetPolicyValue(kTestBrowserPolicyKey, true);

  base::test::TestFuture<std::optional<bool>> future;
  handler_->GetPolicyValue(kTestBrowserPolicyKey, future.GetCallback());
  std::optional<bool> result = future.Take();
  ASSERT_TRUE(result.has_value());
  EXPECT_TRUE(result.value());
}

TEST_F(CruxOriginHandlerTest, GetPolicyValue_UnknownPref_ReturnsNullopt) {
  base::test::TestFuture<std::optional<bool>> result;
  handler_->GetPolicyValue(kUnknownPolicyKey, result.GetCallback());
  EXPECT_FALSE(result.Get().has_value());
}

TEST_F(CruxOriginHandlerTest, GetPolicyValue_ProfilePref_ReturnsValue) {
  // First set a value
  service_->SetPolicyValue(kTestProfilePolicyKey, false);

  base::test::TestFuture<std::optional<bool>> future;
  handler_->GetPolicyValue(kTestProfilePolicyKey, future.GetCallback());
  std::optional<bool> result = future.Take();
  ASSERT_TRUE(result.has_value());
  EXPECT_FALSE(result.value());
}

TEST_F(CruxOriginHandlerTest, SetPolicyValue_KnownPref_ReturnsTrue) {
  base::test::TestFuture<bool> result;
  handler_->SetPolicyValue(kTestBrowserPolicyKey, true, result.GetCallback());
  EXPECT_TRUE(result.Get());

  // Verify the value was actually set
  auto policy_value = service_->GetPolicyValue(kTestBrowserPolicyKey);
  ASSERT_TRUE(policy_value.has_value());
  EXPECT_TRUE(policy_value.value());
}

TEST_F(CruxOriginHandlerTest, SetPolicyValue_UnknownPref_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->SetPolicyValue(kUnknownPolicyKey, true, result.GetCallback());
  EXPECT_FALSE(result.Get());
}

TEST_F(CruxOriginHandlerTest, SetPolicyValue_ProfilePref_ReturnsTrue) {
  base::test::TestFuture<bool> result;
  handler_->SetPolicyValue(kTestProfilePolicyKey, false, result.GetCallback());
  EXPECT_TRUE(result.Get());

  // Verify the value was actually set
  auto policy_value = service_->GetPolicyValue(kTestProfilePolicyKey);
  ASSERT_TRUE(policy_value.has_value());
  EXPECT_FALSE(policy_value.value());
}

// In branded builds, RefreshPurchaseState unconditionally returns true.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxOriginHandlerTest, RefreshPurchaseState_NoSkus_ReturnsFalse) {
  // Reset purchase state - without a SKU service and no prior purchase,
  // refresh should return false.
  CruxOriginPolicyManager::GetInstance()->SetPurchased(false);
  local_state_.ClearPref(kOriginPurchaseValidated);

  base::test::TestFuture<bool> result;
  handler_->RefreshPurchaseState(result.GetCallback());
  EXPECT_FALSE(result.Get());
}
#endif

TEST_F(CruxOriginHandlerTest, GetNeedsRestart_NoChanges_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->GetNeedsRestart(result.GetCallback());
  EXPECT_FALSE(result.Get());
}

TEST_F(CruxOriginHandlerTest,
       GetNeedsRestart_AfterBrowserPolicyChange_ReturnsTrue) {
  // Change a browser policy value
  service_->SetPolicyValue(kTestBrowserPolicyKey, true);

  base::test::TestFuture<bool> result;
  handler_->GetNeedsRestart(result.GetCallback());
  EXPECT_TRUE(result.Get());
}

TEST_F(CruxOriginHandlerTest,
       GetNeedsRestart_AfterProfilePolicyChange_ReturnsTrue) {
  // Change a profile policy value
  service_->SetPolicyValue(kTestProfilePolicyKey, false);

  base::test::TestFuture<bool> result;
  handler_->GetNeedsRestart(result.GetCallback());
  EXPECT_TRUE(result.Get());
}

TEST_F(CruxOriginHandlerTest, GetNeedsRestart_AfterRevert_ReturnsFalse) {
  // Get the original value
  auto original = service_->GetPolicyValue(kTestBrowserPolicyKey);
  ASSERT_TRUE(original.has_value());

  // Change the value
  service_->SetPolicyValue(kTestBrowserPolicyKey, !original.value());
  {
    base::test::TestFuture<bool> result;
    handler_->GetNeedsRestart(result.GetCallback());
    EXPECT_TRUE(result.Get());
  }

  // Revert back to original
  service_->SetPolicyValue(kTestBrowserPolicyKey, original.value());
  {
    base::test::TestFuture<bool> result;
    handler_->GetNeedsRestart(result.GetCallback());
    EXPECT_FALSE(result.Get());
  }
}

// Test fixture for handler with a FakeSkusService wired up.
class CruxOriginHandlerWithSkusTest : public testing::Test {
 public:
  CruxOriginHandlerWithSkusTest() = default;
  ~CruxOriginHandlerWithSkusTest() override = default;

  void SetUp() override {
    feature_list_.InitAndEnableFeature(features::kCruxOrigin);

    local_state_.registry()->RegisterDictionaryPref(kCruxOriginPolicies);
    local_state_.registry()->RegisterBooleanPref(kOriginPurchaseValidated,
                                                 false);
    local_state_.registry()->RegisterBooleanPref(kOriginPoliciesWereEnforced,
                                                 false);
#if BUILDFLAG(IS_LINUX)
    local_state_.registry()->RegisterBooleanPref(kOriginFreeTierAccepted,
                                                 false);
#endif

    local_state_.registry()->RegisterBooleanPref(kTestBrowserPrefName, false);
    profile_prefs_.registry()->RegisterBooleanPref(kTestProfilePrefName, true);

    auto browser_policies = CreateBrowserTestPolicies();
    auto profile_policies = CreateProfileTestPolicies();
    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Init(std::move(browser_policies), std::move(profile_policies),
                  &local_state_);

    fake_skus_service_ = std::make_unique<FakeSkusService>();
    // Seed with a valid response so the constructor's eager
    // CheckPurchaseState completes with a deterministic result.
    fake_skus_service_->SetCredentialSummaryResponse(
        R"({"remaining_credential_count": 1})");
    service_ = std::make_unique<CruxOriginService>(
        &local_state_, &profile_prefs_, kTestProfileId, &mock_policy_service_,
        &mock_policy_service_,
        std::make_unique<SkusTestDelegate>(fake_skus_service_.get()));
    // Wait for the constructor's eager CheckPurchaseState to complete.
    ASSERT_TRUE(base::test::RunUntil([&] { return service_->IsPurchased(); }));

    handler_ = std::make_unique<CruxOriginSettingsHandlerImpl>(service_.get());
  }

  void TearDown() override {
    handler_.reset();
    service_.reset();
    fake_skus_service_.reset();
    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Shutdown();
  }

 protected:
  void CreateTestPolicy(CruxOriginPolicyMap& policies,
                        const std::string& pref_name,
                        bool default_value,
                        bool user_settable) {
    std::string policy_key = base::StrCat({pref_name, ".policy"});
    policies.emplace(
        policy_key,
        CruxOriginPolicyInfo(pref_name, default_value, user_settable,
                              base::StrCat({pref_name, ".crux_origin_key"})));
  }

  CruxOriginPolicyMap CreateBrowserTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestBrowserPrefName, false, true);
    return test_policies;
  }

  CruxOriginPolicyMap CreateProfileTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestProfilePrefName, true, true);
    return test_policies;
  }

  base::test::TaskEnvironment task_environment_;
  base::test::ScopedFeatureList feature_list_;
  TestingPrefServiceSimple local_state_;
  TestingPrefServiceSimple profile_prefs_;
  policy::MockPolicyService mock_policy_service_;
  std::unique_ptr<FakeSkusService> fake_skus_service_;
  std::unique_ptr<CruxOriginService> service_;
  std::unique_ptr<CruxOriginSettingsHandlerImpl> handler_;
};

TEST_F(CruxOriginHandlerWithSkusTest,
       RefreshPurchaseState_WithCredentials_ReturnsTrue) {
  fake_skus_service_->SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 5})");

  base::test::TestFuture<bool> result;
  handler_->RefreshPurchaseState(result.GetCallback());
  EXPECT_TRUE(result.Get());
}

// In branded builds, RefreshPurchaseState unconditionally returns true.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxOriginHandlerWithSkusTest,
       RefreshPurchaseState_NoCredentials_ReturnsFalse) {
  fake_skus_service_->SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 0, "expires_at": ""})");

  base::test::TestFuture<bool> result;
  handler_->RefreshPurchaseState(result.GetCallback());
  EXPECT_FALSE(result.Get());
}
#endif

TEST_F(CruxOriginHandlerWithSkusTest,
       IsCruxOriginUser_WithCredentials_ReturnsTrue) {
  fake_skus_service_->SetCredentialSummaryResponse(
      R"({"remaining_credential_count": 1})");

  base::test::TestFuture<bool> result;
  handler_->IsCruxOriginUser(result.GetCallback());
  EXPECT_TRUE(result.Get());
}

// Test class for when CruxOrigin feature is disabled
class CruxOriginHandlerDisabledTest : public testing::Test {
 public:
  CruxOriginHandlerDisabledTest() = default;
  ~CruxOriginHandlerDisabledTest() override = default;

  void SetUp() override {
    // Explicitly disable the CruxOrigin feature for these tests
    feature_list_.InitAndDisableFeature(features::kCruxOrigin);

    // Register the CruxOrigin policies dictionary pref in local_state
    local_state_.registry()->RegisterDictionaryPref(kCruxOriginPolicies);
    local_state_.registry()->RegisterBooleanPref(kOriginPurchaseValidated,
                                                 false);
    local_state_.registry()->RegisterBooleanPref(kOriginPoliciesWereEnforced,
                                                 false);
#if BUILDFLAG(IS_LINUX)
    local_state_.registry()->RegisterBooleanPref(kOriginFreeTierAccepted,
                                                 false);
#endif

    // Register test preferences (needed for pref service not to crash)
    local_state_.registry()->RegisterBooleanPref(kTestBrowserPrefName, false);
    profile_prefs_.registry()->RegisterBooleanPref(kTestProfilePrefName, true);

    // Create test policies and initialize policy manager
    auto browser_policies = CreateBrowserTestPolicies();
    auto profile_policies = CreateProfileTestPolicies();

    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Init(std::move(browser_policies), std::move(profile_policies),
                  &local_state_);

    // Create the service with both policy services
    service_ = std::make_unique<CruxOriginService>(
        &local_state_, &profile_prefs_, kTestProfileId, &mock_policy_service_,
        &mock_policy_service_, std::make_unique<NullDelegate>());

    // Create the handler
    handler_ = std::make_unique<CruxOriginSettingsHandlerImpl>(service_.get());
  }

  void TearDown() override {
    handler_.reset();
    service_.reset();
    auto* manager = CruxOriginPolicyManager::GetInstance();
    manager->Shutdown();
  }

 protected:
  void CreateTestPolicy(CruxOriginPolicyMap& policies,
                        const std::string& pref_name,
                        bool default_value,
                        bool user_settable) {
    std::string policy_key = base::StrCat({pref_name, ".policy"});
    policies.emplace(
        policy_key,
        CruxOriginPolicyInfo(pref_name, default_value, user_settable,
                              base::StrCat({pref_name, ".crux_origin_key"})));
  }

  CruxOriginPolicyMap CreateBrowserTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestBrowserPrefName, false, true);
    return test_policies;
  }

  CruxOriginPolicyMap CreateProfileTestPolicies() {
    CruxOriginPolicyMap test_policies;
    CreateTestPolicy(test_policies, kTestProfilePrefName, true, true);
    return test_policies;
  }

  base::test::TaskEnvironment task_environment_;
  base::test::ScopedFeatureList feature_list_;
  TestingPrefServiceSimple local_state_;
  TestingPrefServiceSimple profile_prefs_;
  policy::MockPolicyService mock_policy_service_;
  std::unique_ptr<CruxOriginService> service_;
  std::unique_ptr<CruxOriginSettingsHandlerImpl> handler_;
};

// In branded builds, IsCruxOriginUser unconditionally returns true.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxOriginHandlerDisabledTest,
       IsCruxOriginUser_FeatureDisabled_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->IsCruxOriginUser(result.GetCallback());
  EXPECT_FALSE(result.Get());
}
#endif

TEST_F(CruxOriginHandlerDisabledTest,
       GetPolicyValue_FeatureDisabled_ReturnsNullopt) {
  base::test::TestFuture<std::optional<bool>> result;
  handler_->GetPolicyValue(kTestBrowserPolicyKey, result.GetCallback());
  EXPECT_FALSE(result.Get().has_value());
}

TEST_F(CruxOriginHandlerDisabledTest,
       SetPolicyValue_FeatureDisabled_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->SetPolicyValue(kTestBrowserPolicyKey, true, result.GetCallback());
  EXPECT_FALSE(result.Get());
}

// In branded builds, RefreshPurchaseState unconditionally returns true.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxOriginHandlerDisabledTest,
       RefreshPurchaseState_FeatureDisabled_ReturnsFalse) {
  base::test::TestFuture<bool> result;
  handler_->RefreshPurchaseState(result.GetCallback());
  EXPECT_FALSE(result.Get());
}
#endif

}  // namespace crux_origin

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_origin/crux_origin_startup_view.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "base/values.h"
#include "crux/components/crux_origin/pref_names.h"
#include "crux/components/skus/browser/pref_names.h"
#include "build/build_config.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "testing/gtest/include/gtest/gtest.h"

#if BUILDFLAG(IS_LINUX)
#include "base/test/scoped_command_line.h"
#include "crux/components/crux_origin/switches.h"
#endif

class CruxOriginStartupViewTest : public testing::Test {
 public:
  void SetUp() override {
    local_state_.registry()->RegisterBooleanPref(
        crux_origin::kOriginPurchaseValidated, false);
#if BUILDFLAG(IS_LINUX)
    local_state_.registry()->RegisterBooleanPref(
        crux_origin::kOriginFreeTierAccepted, false);
#endif
    local_state_.registry()->RegisterDictionaryPref(skus::prefs::kSkusState);
    CruxOriginStartupView::SetShouldShowDialogForTesting(std::nullopt);
  }

  void TearDown() override {
    CruxOriginStartupView::SetShouldShowDialogForTesting(std::nullopt);
  }

  // Builds a JSON string representing an SKU state entry with credentials.
  // If |has_items| is true, the credentials dict contains a non-empty "items"
  // dict; otherwise it is empty.
  std::string BuildSkuStateJson(bool has_items) {
    if (has_items) {
      return R"({
        "credentials": {
          "items": {
            "origin": "some-credential-value"
          }
        }
      })";
    }
    return R"({
      "credentials": {
        "items": {}
      }
    })";
  }

  void SetSkuCredentials(const std::string& env_key, const std::string& json) {
    base::DictValue skus_state;
    skus_state.Set(env_key, json);
    local_state_.SetDict(skus::prefs::kSkusState, std::move(skus_state));
  }

 protected:
  TestingPrefServiceSimple local_state_;
};

// --- ShouldShowDialog tests ---

TEST_F(CruxOriginStartupViewTest,
       ShouldShowDialogWhenPurchaseNotValidatedAndNoCredentials) {
  // Default state: pref is false, no SKU credentials -> should show.
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldNotShowDialogWhenPurchaseValidatedAndHasCredentials) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", BuildSkuStateJson(/*has_items=*/true));
  EXPECT_FALSE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldShowDialogWhenPurchaseValidatedButNoCredentials) {
  // Pref validated but SKU credentials missing -> should show.
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldShowDialogWhenNotValidatedButHasCredentials) {
  // Has credentials but pref not set -> should show.
  SetSkuCredentials("production", BuildSkuStateJson(/*has_items=*/true));
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldNotShowDialogWhenValidatedAndMultipleEnvCredentials) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  base::DictValue skus_state;
  skus_state.Set("staging", BuildSkuStateJson(/*has_items=*/false));
  skus_state.Set("production", BuildSkuStateJson(/*has_items=*/true));
  local_state_.SetDict(skus::prefs::kSkusState, std::move(skus_state));

  EXPECT_FALSE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldShowDialogWhenCredentialsHaveEmptyItems) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", BuildSkuStateJson(/*has_items=*/false));
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest, ShouldShowDialogWhenSkuStateHasInvalidJson) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", "not-valid-json{{{");
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest,
       ShouldShowDialogWhenSkuStateHasNonStringValue) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  base::DictValue skus_state;
  skus_state.Set("production", 42);  // Not a string.
  local_state_.SetDict(skus::prefs::kSkusState, std::move(skus_state));
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest, ShouldShowDialogWhenCredentialsDictMissing) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", R"({"some_other_key": "value"})");
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest, ShouldShowDialogWhenItemsDictMissing) {
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", R"({"credentials": {"not_items": "value"}})");
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

#if BUILDFLAG(IS_LINUX)
TEST_F(CruxOriginStartupViewTest,
       ShouldNotShowDialogWhenSkipSwitchPresentOnLinux) {
  base::test::ScopedCommandLine scoped_cl;
  scoped_cl.GetProcessCommandLine()->AppendSwitch(
      crux_origin::switches::kSkipOriginStartupDialog);
  EXPECT_FALSE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
  // Switch persists acceptance so future launches without it also skip.
  EXPECT_TRUE(local_state_.GetBoolean(crux_origin::kOriginFreeTierAccepted));
}
#endif  // BUILDFLAG(IS_LINUX)

// --- SetShouldShowDialogForTesting tests ---

TEST_F(CruxOriginStartupViewTest, TestOverrideForceShow) {
  // Even with valid state, the override forces show.
  local_state_.SetBoolean(crux_origin::kOriginPurchaseValidated, true);
  SetSkuCredentials("production", BuildSkuStateJson(/*has_items=*/true));

  CruxOriginStartupView::SetShouldShowDialogForTesting(true);
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest, TestOverrideForceHide) {
  // Even with invalid state, the override forces hide.
  CruxOriginStartupView::SetShouldShowDialogForTesting(false);
  EXPECT_FALSE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

TEST_F(CruxOriginStartupViewTest, TestOverrideResetsToNormal) {
  CruxOriginStartupView::SetShouldShowDialogForTesting(false);
  EXPECT_FALSE(CruxOriginStartupView::ShouldShowDialog(&local_state_));

  CruxOriginStartupView::SetShouldShowDialogForTesting(std::nullopt);
  // Back to normal: default state should show.
  EXPECT_TRUE(CruxOriginStartupView::ShouldShowDialog(&local_state_));
}

// --- IsShowing tests (without needing a widget) ---

TEST_F(CruxOriginStartupViewTest, IsShowingReturnsFalseByDefault) {
  EXPECT_FALSE(CruxOriginStartupView::IsShowing());
}

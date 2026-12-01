/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/history_embeddings/crux_history_embeddings_status.h"

#include <memory>
#include <utility>

#include "base/test/scoped_feature_list.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/history_embeddings/core/history_embeddings_features.h"
#include "crux/components/local_ai/core/pref_names.h"
#include "chrome/browser/prefs/browser_prefs.h"
#include "chrome/test/base/testing_browser_process.h"
#include "chrome/test/base/testing_profile.h"
#include "components/prefs/pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/features.h"
#include "crux/components/ai_chat/core/common/pref_names.h"
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

namespace history_embeddings {

// The setting is captured at profile setup, so each test picks the value the
// embedding services would have been built with before building `profile_`.
// `feature_list_` is a member so the feature is already on by then — otherwise
// the status would read off for two reasons at once.
class CruxHistoryEmbeddingsStatusTest : public testing::Test {
 protected:
  void BuildProfileWithSetting(bool enabled) {
    auto prefs =
        std::make_unique<sync_preferences::TestingPrefServiceSyncable>();
    RegisterUserProfilePrefs(prefs->registry());
    prefs->SetBoolean(local_ai::prefs::kCruxHistoryEmbeddingsEnabled, enabled);
#if BUILDFLAG(ENABLE_AI_CHAT)
    if (seed_send_page_content_) {
      prefs->SetBoolean(
          ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent, true);
    }
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

    TestingProfile::Builder builder;
    builder.SetPrefService(std::move(prefs));
    profile_ = builder.Build();

    // Stands in for CruxProfileManager::InitProfileUserPrefs(), which
    // TestingProfile skips without a TestingProfileManager.
    CruxHistoryEmbeddingsStatus::CreateForProfile(profile_.get(),
                                                   local_state());
  }

  void SetSemanticHistorySearchEnabled(bool enabled) {
    profile_->GetPrefs()->SetBoolean(
        local_ai::prefs::kCruxHistoryEmbeddingsEnabled, enabled);
  }

  PrefService* local_state() {
    return TestingBrowserProcess::GetGlobal()->GetTestingLocalState();
  }

  void SetLocalAiEnabled(bool enabled) {
    local_state()->SetBoolean(local_ai::prefs::kCruxLocalAIEnabled, enabled);
  }

  bool IsProfileRecordedForLocalModels() {
    return local_state()
        ->GetList(local_ai::prefs::kHistoryEmbeddingsEnabledProfiles)
        .contains(profile_->GetBaseName().AsUTF8Unsafe());
  }

  CruxHistoryEmbeddingsStatus* status() {
    return CruxHistoryEmbeddingsStatus::GetForProfile(profile_.get());
  }

  bool seed_send_page_content_ = false;
  base::test::ScopedFeatureList feature_list_{kHistoryEmbeddings};
  content::BrowserTaskEnvironment task_environment_;
  std::unique_ptr<TestingProfile> profile_;
};

TEST_F(CruxHistoryEmbeddingsStatusTest, CapturesTheSettingAtProfileSetup) {
  BuildProfileWithSetting(false);

  EXPECT_FALSE(status()->IsEnabled());

  BuildProfileWithSetting(true);

  EXPECT_TRUE(status()->IsEnabled());
}

// The model is shared by every profile, so each records its own need for it in
// local state, where the model's registration reads it.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       RecordsTheProfileWhileSemanticHistorySearchIsOn) {
  BuildProfileWithSetting(false);
  EXPECT_FALSE(IsProfileRecordedForLocalModels());
  SetSemanticHistorySearchEnabled(true);
  EXPECT_TRUE(IsProfileRecordedForLocalModels());
  SetSemanticHistorySearchEnabled(false);
  EXPECT_FALSE(IsProfileRecordedForLocalModels());
}

// A profile that turned the setting on before the list existed still keeps the
// model once it loads.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       RecordsTheProfileAtProfileSetupWhenAlreadyOn) {
  BuildProfileWithSetting(true);
  EXPECT_TRUE(IsProfileRecordedForLocalModels());
}

TEST_F(CruxHistoryEmbeddingsStatusTest, HoldsTheSettingWhenThePrefTurnsOn) {
  BuildProfileWithSetting(false);

  SetSemanticHistorySearchEnabled(true);

  // The services are still running with the setting they were built with.
  EXPECT_FALSE(status()->IsEnabled());
}

TEST_F(CruxHistoryEmbeddingsStatusTest, HoldsTheSettingWhenThePrefTurnsOff) {
  BuildProfileWithSetting(true);

  SetSemanticHistorySearchEnabled(false);

  EXPECT_TRUE(status()->IsEnabled());
}

#if BUILDFLAG(ENABLE_AI_CHAT)

// Tab Focus can only send page content while this index exists, so turning the
// index off has to withdraw that consent rather than park it until the index
// comes back.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       TurningSemanticHistorySearchOffWithdrawsSendPageContent) {
  BuildProfileWithSetting(true);
  profile_->GetPrefs()->SetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent, true);

  SetSemanticHistorySearchEnabled(false);

  EXPECT_FALSE(profile_->GetPrefs()->GetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent));
}

TEST_F(CruxHistoryEmbeddingsStatusTest,
       TurningSemanticHistorySearchOnLeavesSendPageContent) {
  BuildProfileWithSetting(false);
  profile_->GetPrefs()->SetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent, true);

  SetSemanticHistorySearchEnabled(true);

  EXPECT_TRUE(profile_->GetPrefs()->GetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent));
}

// The Local AI master switch only takes effect on relaunch, so a profile can
// start with the index unavailable and no pref change to observe.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       StartingWithTheIndexUnavailableWithdrawsSendPageContent) {
  SetLocalAiEnabled(false);
  seed_send_page_content_ = true;

  BuildProfileWithSetting(true);

  EXPECT_FALSE(profile_->GetPrefs()->GetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent));
}

// The Local AI master switch turns the index off just as surely, so it has to
// withdraw the consent too. It lives in local state, hence its own registrar.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       TurningOffLocalAiWithdrawsSendPageContent) {
  BuildProfileWithSetting(true);
  profile_->GetPrefs()->SetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent, true);

  SetLocalAiEnabled(false);

  EXPECT_FALSE(profile_->GetPrefs()->GetBoolean(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent));
}

// The pref is only registered when the AI Chat feature is on at runtime, and
// touching an unregistered pref is fatal, so the observer has to check the
// feature rather than the buildflag.
TEST_F(CruxHistoryEmbeddingsStatusTest,
       TurningSemanticHistorySearchOffWithoutAIChatLeavesUnregisteredPref) {
  base::test::ScopedFeatureList disable_ai_chat;
  disable_ai_chat.InitAndDisableFeature(ai_chat::features::kAIChat);
  BuildProfileWithSetting(true);
  ASSERT_FALSE(profile_->GetPrefs()->FindPreference(
      ai_chat::prefs::kCruxAIChatTabOrganizationSendPageContent));

  SetSemanticHistorySearchEnabled(false);

  EXPECT_TRUE(status()->NeedsRestart());
}

#endif  // BUILDFLAG(ENABLE_AI_CHAT)

}  // namespace history_embeddings

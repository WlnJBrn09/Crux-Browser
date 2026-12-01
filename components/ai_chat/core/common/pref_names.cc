/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/ai_chat/core/common/pref_names.h"

#include <string_view>

#include "base/time/time.h"
#include "crux/components/ai_chat/core/common/constants.h"
#include "crux/components/ai_chat/core/common/features.h"
#include "components/prefs/pref_registry_simple.h"

namespace ai_chat::prefs {

void RegisterProfilePrefs(PrefRegistrySimple* registry) {
  if (ai_chat::features::IsAIChatEnabled()) {
    registry->RegisterTimePref(kLastAcceptedDisclaimer, {});
    registry->RegisterBooleanPref(kCruxChatStorageEnabled, true);
    registry->RegisterBooleanPref(kCruxChatAutocompleteProviderEnabled, true);
    registry->RegisterBooleanPref(kUserDismissedPremiumPrompt, false);
    registry->RegisterBooleanPref(kUserDismissedStorageNotice, false);
#if BUILDFLAG(IS_ANDROID)
    registry->RegisterBooleanPref(kCruxChatSubscriptionActiveAndroid, false);
    registry->RegisterStringPref(kCruxChatPurchaseTokenAndroid, "");
    registry->RegisterStringPref(kCruxChatPackageNameAndroid, "");
    registry->RegisterStringPref(kCruxChatProductIdAndroid, "");
    registry->RegisterStringPref(kCruxChatOrderIdAndroid, "");
    // 0 is not linked
    registry->RegisterIntegerPref(kCruxChatSubscriptionLinkStatusAndroid, 0);
#endif
    registry->RegisterBooleanPref(kCruxAIChatContextMenuEnabled, true);
    registry->RegisterBooleanPref(kCruxAIChatShowToolbarButton, true);
    registry->RegisterBooleanPref(kCruxAIChatToolbarButtonOpensFullPage,
                                  false);
    registry->RegisterBooleanPref(kCruxAIChatTabOrganizationEnabled, true);
    registry->RegisterStringPref(kCruxAIChatTabOrganizationModelKey,
                                 kChatAutomaticModelKey);
    // Off by default: this uploads page content, so it needs its own opt-in.
    registry->RegisterBooleanPref(kCruxAIChatTabOrganizationSendPageContent,
                                  false);
    registry->RegisterBooleanPref(kCruxAIChatUserCustomizationEnabled, true);
    registry->RegisterBooleanPref(kCruxAIChatUserMemoryEnabled, true);
    registry->RegisterDictionaryPref(kCruxAIChatUserCustomizations);
    registry->RegisterListPref(kCruxAIChatUserMemories);
    registry->RegisterDictionaryPref(kCruxAIChatSkills);
    registry->RegisterBooleanPref(kCruxAIChatOllamaFetchEnabled, false);
    registry->RegisterStringPref(kCruxAIChatConversationShares, "");
    registry->RegisterDictionaryPref(kAIChatObliviousHttpKeyConfigs);
    registry->RegisterTimePref(kRemoteModelsCachedAt, {});
  }
  registry->RegisterBooleanPref(kEnabledByPolicy, true);
}

void RegisterProfilePrefsForMigration(PrefRegistrySimple* registry) {
  if (ai_chat::features::IsAIChatEnabled()) {
    registry->RegisterBooleanPref(kObseleteCruxChatAutoGenerateQuestions,
                                  false);
  }
}

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  // Added 11/2023
  registry->RegisterDictionaryPref(kCruxChatPremiumCredentialCache);
  registry->RegisterBooleanPref(kNtpInputDayZeroEnabled, false);
  registry->RegisterStringPref(kNtpInputSourceSuffix, "");
}

}  // namespace ai_chat::prefs

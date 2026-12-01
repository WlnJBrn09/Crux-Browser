/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_PREF_NAMES_H_

#include "base/component_export.h"
#include "build/build_config.h"

class PrefRegistrySimple;

namespace ai_chat::prefs {

inline constexpr char kLastAcceptedDisclaimer[] =
    "crux.ai_chat.last_accepted_disclaimer";
inline constexpr char kCruxChatStorageEnabled[] =
    "crux.ai_chat.storage_enabled";
inline constexpr char kCruxChatAutocompleteProviderEnabled[] =
    "crux.ai_chat.autocomplete_provider_enabled";
inline constexpr char kCruxChatP3AChatCountWeeklyStorage[] =
    "crux.ai_chat.p3a_chat_count";
inline constexpr char kCruxChatP3AChatWithHistoryCountWeeklyStorage[] =
    "crux.ai_chat.p3a_chat_with_history_count";
inline constexpr char kCruxChatP3AChatDurationsWeeklyStorage[] =
    "crux.ai_chat.p3a_chat_durations";
inline constexpr char kCruxChatP3APromptCountWeeklyStorage[] =
    "crux.ai_chat.p3a_prompt_count";
inline constexpr char kCruxChatP3ASkillsWeeklySessionsStorage[] =
    "crux.ai_chat.p3a_skills_weekly_sessions";
inline constexpr char kCruxChatP3ASkillsExplicitSelectionStorage[] =
    "crux.ai_chat.p3a_skills_explicit_selection";
inline constexpr char kCruxChatP3ASkillsPromptCountStorage[] =
    "crux.ai_chat.p3a_skills_prompt_count";
inline constexpr char kCruxChatP3ASessionDurationWithSkillStorage[] =
    "crux.ai_chat.p3a_session_duration_with_skill";
inline constexpr char kCruxChatP3ASkillsLastEngagementTime[] =
    "crux.ai_chat.p3a_skills_last_engagement_time";
inline constexpr char kCruxChatP3ASkillsUsedStorage[] =
    "crux.ai_chat.p3a_skills_used";
// Stores Leo Premium credentials that have already been fetched from the
// SKU SDK but were not used because the chat server was unavailable.
inline constexpr char kCruxChatPremiumCredentialCache[] =
    "crux.ai_chat.premium_credential_cache";
// Per-model OHTTP key config cache. Dict keyed by model name.
inline constexpr char kAIChatObliviousHttpKeyConfigs[] =
    "crux.ai_chat.oblivious_http_key_configs";
inline constexpr char kUserDismissedPremiumPrompt[] =
    "crux.ai_chat.user_dismissed_premium_prompt";
inline constexpr char kUserDismissedStorageNotice[] =
    "crux.ai_chat.user_dismissed_storage_notice";
inline constexpr char kCruxChatP3AOmniboxOpenWeeklyStorage[] =
    "crux.ai_chat.p3a_omnibox_open";
inline constexpr char kCruxChatP3AOmniboxAutocompleteWeeklyStorage[] =
    "crux.ai_chat.p3a_omnibox_autocomplete";
inline constexpr char kCruxChatP3ALastPremiumCheck[] =
    "crux.ai_chat.p3a_last_premium_check";
inline constexpr char kCruxChatP3ALastPremiumStatus[] =
    "crux.ai_chat.p3a_last_premium_status";
inline constexpr char kCruxChatP3AFirstUsageTime[] =
    "crux.ai_chat.p3a_first_usage_time";
inline constexpr char kCruxChatP3ALastUsageTime[] =
    "crux.ai_chat.p3a_last_usage_time";
inline constexpr char kCruxChatP3AUsedSecondDay[] =
    "crux.ai_chat.p3a_used_second_day";
inline constexpr char kCruxChatP3AContextMenuUsages[] =
    "crux.ai_chat.p3a_context_menu_usages";
inline constexpr char kCruxChatP3AEntryPointUsages[] =
    "crux.ai_chat.p3a_entry_point_usages";
inline constexpr char kCruxChatP3ASidebarUsages[] =
    "crux.ai_chat.p3a_sidebar_usages";
inline constexpr char kCruxChatP3AFullPageSwitches[] =
    "crux.ai_chat.p3a_full_page_switches";
inline constexpr char kCruxChatP3ALastContextMenuUsageTime[] =
    "crux.ai_chat.p3a_last_context_menu_time";
inline constexpr char kCruxChatP3AFirstChatPromptsReported[] =
    "crux.ai_chat.p3a_first_chat_prompts_reported";
inline constexpr char kCruxChatP3AContextSourceUsages[] =
    "crux.ai_chat.p3a_context_source_usages";
inline constexpr char kCruxChatP3ARateLimitStops[] =
    "crux.ai_chat.p3a_rate_limit_stops";
inline constexpr char kCruxChatP3AContextLimits[] =
    "crux.ai_chat.p3a_context_limits";
inline constexpr char kTabFocusP3ATotalTabCount[] =
    "crux.ai_chat.p3a_tab_focus_total_tab_count";
inline constexpr char kTabFocusP3AMaxTabCount[] =
    "crux.ai_chat.p3a_tab_focus_max_tab_count";
inline constexpr char kTabFocusP3ASessionCount[] =
    "crux.ai_chat.p3a_tab_focus_session_count";
inline constexpr char kTabFocusP3ALastUsageTime[] =
    "crux.ai_chat.p3a_tab_focus_last_usage_time";
#if BUILDFLAG(IS_ANDROID)
inline constexpr char kCruxChatSubscriptionActiveAndroid[] =
    "crux.ai_chat.subscription_active_android";
inline constexpr char kCruxChatPurchaseTokenAndroid[] =
    "crux.ai_chat.purchase_token_android";
inline constexpr char kCruxChatPackageNameAndroid[] =
    "crux.ai_chat.package_name_android";
inline constexpr char kCruxChatProductIdAndroid[] =
    "crux.ai_chat.product_id_android";
inline constexpr char kCruxChatOrderIdAndroid[] =
    "crux.ai_chat.order_id_android";
inline constexpr char kCruxChatSubscriptionLinkStatusAndroid[] =
    "crux.ai_chat.subscription_link_status_android";
#endif
inline constexpr char kCruxAIChatContextMenuEnabled[] =
    "crux.ai_chat.context_menu_enabled";

// Indicates whether a toolbar button can be shown on a normal browser UI
inline constexpr char kCruxAIChatShowToolbarButton[] =
    "crux.ai_chat.show_toolbar_button";
inline constexpr char kCruxAIChatToolbarButtonOpensFullPage[] =
    "crux.ai_chat.toolbar_button_opens_full_page";

// Used to indicate whether the feature is enabled by group policy.
inline constexpr char kEnabledByPolicy[] = "crux.ai_chat.enabled_by_policy";
inline constexpr char kObseleteCruxChatAutoGenerateQuestions[] =
    "crux.ai_chat.auto_generate_questions";

inline constexpr char kCruxAIChatTabOrganizationEnabled[] =
    "crux.ai_chat.tab_organization_enabled";
inline constexpr char kCruxAIChatTabOrganizationModelKey[] =
    "crux.ai_chat.tab_organization_model_key";
// Whether tab organization may send excerpts of each tab's page text, not
// just its title and origin. Separate from the history embeddings setting:
// that one only promises on-device indexing, and opting into local search
// must not silently opt a user into uploading page content. Passages are
// only available when history embeddings is also on, since that is what
// builds the index.
inline constexpr char kCruxAIChatTabOrganizationSendPageContent[] =
    "crux.ai_chat.tab_organization_send_page_content";

inline constexpr char kNtpInputDayZeroEnabled[] =
    "crux.ai_chat.ntp_input_day_zero_enabled";
// Suffix appended to the `newtab_v2` search source: "c" if the NTP input was
// enabled at first run, otherwise "b".
inline constexpr char kNtpInputSourceSuffix[] =
    "crux.ai_chat.ntp_input_source_suffix";

inline constexpr char kCruxAIChatUserCustomizationEnabled[] =
    "crux.ai_chat.user_customization_enabled";
inline constexpr char kCruxAIChatUserCustomizations[] =
    "crux.ai_chat.user_customizations";
inline constexpr char kCruxAIChatUserMemoryEnabled[] =
    "crux.ai_chat.user_memory_enabled";
inline constexpr char kCruxAIChatUserMemories[] =
    "crux.ai_chat.user_memories";
// Note: Pref key kept as 'smart_modes' for backward compatibility
// (feature is now called 'skills').
inline constexpr char kCruxAIChatSkills[] = "crux.ai_chat.smart_modes";
inline constexpr char kCruxAIChatOllamaFetchEnabled[] =
    "crux.ai_chat.ollama_fetch_enabled";
// Record of the conversations the user has shared, so that they can be listed
// and deleted. OSCrypt-encrypted, then base64-encoded, because it contains the
// decryption key of each shared conversation.
inline constexpr char kCruxAIChatConversationShares[] =
    "crux.ai_chat.conversation_shares";
// Stores the time at which the remote model list was last successfully fetched
// and cached to disk. Used for TTL checks without reading the cache file.
inline constexpr char kRemoteModelsCachedAt[] =
    "crux.ai_chat.remote_models_cached_at";

COMPONENT_EXPORT(AI_CHAT_COMMON)
void RegisterProfilePrefs(PrefRegistrySimple* registry);

COMPONENT_EXPORT(AI_CHAT_COMMON)
void RegisterProfilePrefsForMigration(PrefRegistrySimple* registry);

COMPONENT_EXPORT(AI_CHAT_COMMON)
void RegisterLocalStatePrefs(PrefRegistrySimple* registry);

}  // namespace ai_chat::prefs

#endif  // CRUX_COMPONENTS_AI_CHAT_CORE_COMMON_PREF_NAMES_H_

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_LOCAL_AI_CORE_PREF_NAMES_H_
#define CRUX_COMPONENTS_LOCAL_AI_CORE_PREF_NAMES_H_

class PrefRegistrySimple;

namespace local_ai::prefs {

// Profile-scoped: per-profile history embeddings on/off. Surfaced as the
// "Semantic history search" toggle in crux://settings/privacy.
inline constexpr char kCruxHistoryEmbeddingsEnabled[] =
    "crux.history_embeddings_enabled";

// Local-state-scoped: base names of the profiles whose
// `kCruxHistoryEmbeddingsEnabled` is on, kept so a profile that is not loaded
// still counts. The EmbeddingGemma model is shared by every profile, and is
// only registered for download and update while this is not empty.
inline constexpr char kHistoryEmbeddingsEnabledProfiles[] =
    "crux.local_ai.history_embeddings_enabled_profiles";

// Local-state-scoped: umbrella master switch for all local AI features.
// Surfaced as the Crux Origin Settings "Local AI" toggle. When false,
// every local AI surface (history embeddings UI, the crux-history-embeddings
// chrome://flags entry, the EmbeddingGemma model component install, ...) is
// dormant regardless of the per-profile toggle.
inline constexpr char kCruxLocalAIEnabled[] = "crux.local_ai_enabled";

// Profile-scoped: whether to ask this user before downloading the on-device
// speech recognition model. False once the user blocks the prompt with "Don't
// ask again". One person's choice, so it does not follow the model, which every
// profile shares.
inline constexpr char kAskEnableOnDeviceSpeechModel[] =
    "crux.local_ai.ask_enable_on_device_speech_model";

// Local-state-scoped: whether the user enabled the English on-device speech
// recognition model, which allowing its download does. The consent covers only
// the English model. The model is only registered for download and update while
// this is true. Cleared when on-device speech recognition is no longer allowed,
// so turning it back on asks again rather than downloading.
inline constexpr char kOnDeviceSpeechEnglishModelEnabled[] =
    "crux.local_ai.on_device_speech_model_enabled";

// Local-state-scoped: whether the user enabled the multilingual on-device
// speech recognition model, which allowing its download does. The consent
// covers only the multilingual model. The model is only registered for download
// and update while this is true. Cleared when on-device speech recognition is
// no longer allowed or `kCruxOnDeviceSpeechMultilingual` is disabled, so
// turning them back on asks again rather than downloading.
inline constexpr char kOnDeviceSpeechMultilingualModelEnabled[] =
    "crux.local_ai.on_device_speech_multilingual_model_enabled";

void RegisterProfilePrefs(PrefRegistrySimple* registry);
void RegisterLocalStatePrefs(PrefRegistrySimple* registry);

}  // namespace local_ai::prefs

#endif  // CRUX_COMPONENTS_LOCAL_AI_CORE_PREF_NAMES_H_

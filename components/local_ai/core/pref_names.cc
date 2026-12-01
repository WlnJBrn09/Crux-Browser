/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/local_ai/core/pref_names.h"

#include "components/prefs/pref_registry_simple.h"

namespace local_ai::prefs {

void RegisterProfilePrefs(PrefRegistrySimple* registry) {
  registry->RegisterBooleanPref(kCruxHistoryEmbeddingsEnabled, false);
  registry->RegisterBooleanPref(kAskEnableOnDeviceSpeechModel, true);
}

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  registry->RegisterBooleanPref(kCruxLocalAIEnabled, true);
  registry->RegisterListPref(kHistoryEmbeddingsEnabledProfiles);
  registry->RegisterBooleanPref(kOnDeviceSpeechEnglishModelEnabled, false);
  registry->RegisterBooleanPref(kOnDeviceSpeechMultilingualModelEnabled, false);
}

}  // namespace local_ai::prefs

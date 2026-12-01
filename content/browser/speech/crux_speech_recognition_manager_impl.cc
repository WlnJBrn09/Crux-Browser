// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/content/browser/speech/crux_speech_recognition_manager_impl.h"

#include <memory>

#include "base/feature_list.h"
#include "crux/components/local_ai/core/features.h"
#include "crux/content/browser/speech/crux_on_device_speech_recognition_engine.h"
#include "content/browser/speech/on_device_speech_recognition_engine_impl.h"

namespace content {

// Whether to use Crux's engine for on-device speech recognition sessions.
bool IsCruxOnDeviceSpeechRecognitionEnabled() {
  return base::FeatureList::IsEnabled(
      local_ai::kCruxOnDeviceSpeechRecognition);
}

// Builds the engine for the on-device branch.
std::unique_ptr<SpeechRecognitionEngine> CreateOnDeviceSpeechRecognitionEngine(
    const SpeechRecognitionSessionConfig& config) {
  if (IsCruxOnDeviceSpeechRecognitionEnabled()) {
    return std::make_unique<CruxOnDeviceSpeechRecognitionEngine>(config);
  }
  return std::make_unique<OnDeviceSpeechRecognitionEngine>(config);
}

}  // namespace content

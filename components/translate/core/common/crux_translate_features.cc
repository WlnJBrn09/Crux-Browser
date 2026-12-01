/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/translate/core/common/crux_translate_features.h"

#include "base/command_line.h"
#include "crux/components/translate/core/common/crux_translate_switches.h"

namespace translate {

BASE_FEATURE(kUseCruxTranslateGo,
             base::FeatureState::FEATURE_ENABLED_BY_DEFAULT);

const base::FeatureParam<bool> kUpdateLanguageListParam{
    &kUseCruxTranslateGo, "update-languages", false};

BASE_FEATURE(kCruxEnableAutoTranslate,
             base::FeatureState::FEATURE_DISABLED_BY_DEFAULT);

bool IsCruxTranslateGoAvailable() {
  return base::FeatureList::IsEnabled(kUseCruxTranslateGo);
}

bool ShouldUpdateLanguagesList() {
  return IsCruxTranslateGoAvailable() && kUpdateLanguageListParam.Get();
}

bool UseGoogleTranslateEndpoint() {
  return IsCruxTranslateGoAvailable() &&
         base::CommandLine::ForCurrentProcess()->HasSwitch(
             switches::kCruxTranslateUseGoogleEndpoint);
}

bool IsCruxAutoTranslateEnabled() {
  return base::FeatureList::IsEnabled(kCruxEnableAutoTranslate);
}

}  // namespace translate

// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "base/feature_list.h"
#include "crux/ui/webui/custom_profile_image/buildflags/buildflags.h"
#include "content/public/browser/web_ui_data_source.h"

#if BUILDFLAG(ENABLE_CUSTOM_PROFILE_IMAGE)
#include "crux/browser/ui/webui/custom_profile_image/features.h"
#include "crux/grit/crux_generated_resources_webui_strings.h"
#endif  // BUILDFLAG(ENABLE_CUSTOM_PROFILE_IMAGE)

namespace {

void AddProfileCustomizationData(content::WebUIDataSource* source) {
  bool enabled = false;
#if BUILDFLAG(ENABLE_CUSTOM_PROFILE_IMAGE)
  source->AddLocalizedStrings(webui::kCustomProfileImageStrings);
  enabled = base::FeatureList::IsEnabled(
      custom_profile_image::features::kCruxCustomProfileImage);
#endif  // BUILDFLAG(ENABLE_CUSTOM_PROFILE_IMAGE)

  source->AddBoolean("customProfileImageEnabled", enabled);
}

}  // namespace

#include <chrome/browser/ui/webui/signin/profile_customization_ui.cc>

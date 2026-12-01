/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/content_settings/crux_content_setting_image_models.h"

#include <algorithm>

#include "crux/browser/ui/content_settings/crux_autoplay_blocked_image_model.h"
#include "third_party/widevine/cdm/buildflags.h"

void CruxGenerateContentSettingImageModels(
    std::vector<std::unique_ptr<ContentSettingImageModel>>* result) {
  auto to_remove = std::ranges::remove_if(*result, [](const auto& m) {
    return std::ranges::contains(kCruxRemovedContentSettingImageTypes,
                                 m->image_type());
  });
  result->erase(to_remove.begin(), to_remove.end());

  result->push_back(std::make_unique<CruxAutoplayBlockedImageModel>());
}

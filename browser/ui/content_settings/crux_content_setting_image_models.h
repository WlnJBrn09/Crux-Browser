/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_CONTENT_SETTING_IMAGE_MODELS_H_
#define CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_CONTENT_SETTING_IMAGE_MODELS_H_

#include <array>
#include <memory>
#include <vector>

#include "chrome/browser/ui/content_settings/content_setting_image_model.h"

// Image models removed so that their related icons don't appear in the URL
// bar:
// - Cookies (https://github.com/brave/brave-browser/issues/1197)
// - JavaScript (https://github.com/brave/brave-browser/issues/199)
// - StorageAccess (https://github.com/brave/brave-browser/issues/56810)
inline constexpr auto kCruxRemovedContentSettingImageTypes =
    std::to_array<ContentSettingImageModel::ImageType>({
        ContentSettingImageModel::ImageType::kCookies,
        ContentSettingImageModel::ImageType::kJavaScript,
        ContentSettingImageModel::ImageType::kStorageAccess,
    });

void CruxGenerateContentSettingImageModels(
    std::vector<std::unique_ptr<ContentSettingImageModel>>*);

#endif  // CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_CONTENT_SETTING_IMAGE_MODELS_H_

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_AUTOPLAY_BLOCKED_IMAGE_MODEL_H_
#define CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_AUTOPLAY_BLOCKED_IMAGE_MODEL_H_

#include <memory>

#include "chrome/browser/ui/content_settings/content_setting_image_model.h"

namespace content {
class Page;
}

class CruxAutoplayBlockedImageModel : public ContentSettingSimpleImageModel {
 public:
  CruxAutoplayBlockedImageModel();
  CruxAutoplayBlockedImageModel(const CruxAutoplayBlockedImageModel&) =
      delete;
  CruxAutoplayBlockedImageModel& operator=(
      const CruxAutoplayBlockedImageModel&) = delete;
  bool UpdateAndGetVisibility(content::WebContents* web_contents) override;
  std::unique_ptr<ContentSettingBubbleModel> CreateBubbleModelImpl(
      ContentSettingBubbleModel::Delegate* delegate,
      content::Page& page) override;
};

#endif  // CRUX_BROWSER_UI_CONTENT_SETTINGS_CRUX_AUTOPLAY_BLOCKED_IMAGE_MODEL_H_

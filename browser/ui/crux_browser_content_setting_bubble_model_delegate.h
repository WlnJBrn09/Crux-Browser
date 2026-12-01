/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_BROWSER_CONTENT_SETTING_BUBBLE_MODEL_DELEGATE_H_
#define CRUX_BROWSER_UI_CRUX_BROWSER_CONTENT_SETTING_BUBBLE_MODEL_DELEGATE_H_

#include "base/memory/raw_ref.h"
#include "chrome/browser/ui/browser_content_setting_bubble_model_delegate.h"

class BrowserWindowInterface;

class CruxBrowserContentSettingBubbleModelDelegate
    : public BrowserContentSettingBubbleModelDelegate {
 public:
  explicit CruxBrowserContentSettingBubbleModelDelegate(
      BrowserWindowInterface* browser);
  CruxBrowserContentSettingBubbleModelDelegate(
      const CruxBrowserContentSettingBubbleModelDelegate&) = delete;
  CruxBrowserContentSettingBubbleModelDelegate& operator=(
      const CruxBrowserContentSettingBubbleModelDelegate&) = delete;
  ~CruxBrowserContentSettingBubbleModelDelegate() override;

  void ShowWidevineLearnMorePage();
  void ShowLearnMorePage(ContentSettingsType type) override;

 private:
  const raw_ref<BrowserWindowInterface> browser_;
};

#endif  // CRUX_BROWSER_UI_CRUX_BROWSER_CONTENT_SETTING_BUBBLE_MODEL_DELEGATE_H_

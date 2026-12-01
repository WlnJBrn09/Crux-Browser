/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_TOOLBAR_CRUX_LOCATION_BAR_MODEL_DELEGATE_H_
#define CRUX_BROWSER_UI_TOOLBAR_CRUX_LOCATION_BAR_MODEL_DELEGATE_H_

#include "base/compiler_specific.h"
#include "chrome/browser/ui/toolbar/chrome_location_bar_model_delegate.h"

class CruxLocationBarModelDelegate : public ChromeLocationBarModelDelegate {
 public:
  CruxLocationBarModelDelegate();
  CruxLocationBarModelDelegate(const CruxLocationBarModelDelegate&) = delete;
  CruxLocationBarModelDelegate& operator=(
      const CruxLocationBarModelDelegate&) = delete;
  ~CruxLocationBarModelDelegate() override;
  static void FormattedStringFromURL(const GURL& url,
                                     std::u16string* new_formatted_url);

  // LocationBarModelDelegate:
  const gfx::VectorIcon* GetVectorIconOverride() const override;
  std::u16string FormattedStringWithEquivalentMeaning(
      const GURL& url,
      const std::u16string& formatted_url) const override;
  bool GetURL(GURL* url) const override;
};

#endif  // CRUX_BROWSER_UI_TOOLBAR_CRUX_LOCATION_BAR_MODEL_DELEGATE_H_

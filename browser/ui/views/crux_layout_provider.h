/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_LAYOUT_PROVIDER_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_LAYOUT_PROVIDER_H_

#include "chrome/browser/ui/views/chrome_layout_provider.h"

// Crux-specific corner radius tokens, appended after Chrome's so they can be
// resolved by `CruxLayoutProvider`.
enum ExtendedShapeContextTokens : views::ShapeContextToken {
  kExtendedShapeContextTokenStart = kChromeShapeContextTokenEnd,
  kRoundedCornersBorderRadius,
  kRoundedCornersBorderRadiusAtWindowCorner,
  kExtendedShapeContextTokenEnd
};

class CruxLayoutProvider : public ChromeLayoutProvider {
 public:
  CruxLayoutProvider() = default;
  CruxLayoutProvider(const CruxLayoutProvider&) = delete;
  CruxLayoutProvider& operator=(const CruxLayoutProvider&) = delete;
  ~CruxLayoutProvider() override = default;

  using ChromeLayoutProvider::GetCornerRadiusMetric;
  int GetCornerRadiusMetric(views::Emphasis emphasis,
                            const gfx::Size& size = gfx::Size()) const override;
  int GetCornerRadiusMetric(views::ShapeContextToken token,
                            const gfx::Size& size = gfx::Size()) const override;
  int GetDistanceMetric(int metric) const override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_LAYOUT_PROVIDER_H_

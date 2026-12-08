/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/crux_layout_provider.h"

// static
std::unique_ptr<views::LayoutProvider>
ChromeLayoutProvider::CreateLayoutProvider() {
  return std::make_unique<CruxLayoutProvider>();
}

// Crux is square everywhere, like the tiling desktops it is built for:
// menus, bubbles, buttons, fields and web contents have no rounded corners.
int CruxLayoutProvider::GetCornerRadiusMetric(views::Emphasis emphasis,
                                               const gfx::Size& size) const {
  return 0;
}

int CruxLayoutProvider::GetCornerRadiusMetric(views::ShapeContextToken token,
                                               const gfx::Size& size) const {
  return 0;
}

int CruxLayoutProvider::GetDistanceMetric(int metric) const {
  if (metric == views::DISTANCE_CONTROL_VERTICAL_TEXT_PADDING) {
    return 8;
  }

  return ChromeLayoutProvider::GetDistanceMetric(metric);
}

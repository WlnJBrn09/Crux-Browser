/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_GROUP_HIGHLIGHT_H_
#define CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_GROUP_HIGHLIGHT_H_

#include "chrome/browser/ui/views/tabs/tab_group_highlight.h"
#include "ui/base/metadata/metadata_header_macros.h"

class CruxTabGroupHighlight : public TabGroupHighlight {
  METADATA_HEADER(CruxTabGroupHighlight, TabGroupHighlight)
 public:
  using TabGroupHighlight::TabGroupHighlight;
  ~CruxTabGroupHighlight() override;

 private:
  // TabGroupHighlight:
  SkPath GetPath() const override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_TABS_CRUX_TAB_GROUP_HIGHLIGHT_H_

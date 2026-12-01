/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_BROWSER_ACTIONS_H_
#define CRUX_BROWSER_UI_CRUX_BROWSER_ACTIONS_H_

#include "chrome/browser/ui/browser_actions.h"

// Add more side panel actions for our playlist/chat panels.
class CruxBrowserActions : public BrowserActions {
 public:
  explicit CruxBrowserActions(BrowserWindowInterface* bwi);
  ~CruxBrowserActions() override;

 private:
  void InitializeBrowserActions() override;
};

#endif  // CRUX_BROWSER_UI_CRUX_BROWSER_ACTIONS_H_

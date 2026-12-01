/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_VIEWS_DELEGATE_LINUX_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_VIEWS_DELEGATE_LINUX_H_

#include "chrome/browser/ui/views/chrome_views_delegate.h"

class CruxViewsDelegateLinux : public ChromeViewsDelegate {
 public:
  CruxViewsDelegateLinux() = default;
  CruxViewsDelegateLinux(const CruxViewsDelegateLinux&) = delete;
  CruxViewsDelegateLinux& operator=(const CruxViewsDelegateLinux&) = delete;
  ~CruxViewsDelegateLinux() override = default;
 private:
  // ChromeViewsDelegate overrides:
  gfx::ImageSkia* GetDefaultWindowIcon() const override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_VIEWS_DELEGATE_LINUX_H_

/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_BROWSER_WIDGET_H_
#define CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_BROWSER_WIDGET_H_

#include "base/memory/raw_ptr.h"
#include "base/memory/scoped_refptr.h"
#include "build/build_config.h"
#include "chrome/browser/ui/views/frame/browser_widget.h"
#include "ui/color/color_provider_key.h"

class CustomThemeSupplier;

class CruxBrowserWidget : public BrowserWidget {
 public:
  explicit CruxBrowserWidget(BrowserView* browser_view);
  CruxBrowserWidget(const CruxBrowserWidget&) = delete;
  CruxBrowserWidget& operator=(const CruxBrowserWidget&) = delete;
  ~CruxBrowserWidget() override;

  const BrowserView* browser_view() const { return view_; }

  // BrowserFrame overrides:
  ui::ColorProviderKey::ThemeInitializerSupplier* GetCustomTheme()
      const override;
  views::internal::RootView* CreateRootView() override;
  void SetTabDragKind(TabDragKind kind) override;
  ui::ColorProviderKey GetColorProviderKey() const override;

 private:
  raw_ptr<BrowserView> view_ = nullptr;
  scoped_refptr<CustomThemeSupplier> theme_supplier_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_BROWSER_WIDGET_H_

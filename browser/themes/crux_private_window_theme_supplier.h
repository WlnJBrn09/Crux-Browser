/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_THEMES_CRUX_PRIVATE_WINDOW_THEME_SUPPLIER_H_
#define CRUX_BROWSER_THEMES_CRUX_PRIVATE_WINDOW_THEME_SUPPLIER_H_

#include "chrome/browser/themes/custom_theme_supplier.h"

// A theme supplier for private (or tor) window.
class CruxPrivateWindowThemeSupplier : public CustomThemeSupplier {
 public:
  explicit CruxPrivateWindowThemeSupplier(bool private_window);

  CruxPrivateWindowThemeSupplier(const CruxPrivateWindowThemeSupplier&) =
      delete;
  CruxPrivateWindowThemeSupplier& operator=(
      const CruxPrivateWindowThemeSupplier&) = delete;

 protected:
  ~CruxPrivateWindowThemeSupplier() override;

  void AddColorMixers(ui::ColorProvider* provider,
                      const ui::ColorProviderKey& key) const override;

  // false if this is for tor window.
  bool for_private_window_ = true;
};

#endif  // CRUX_BROWSER_THEMES_CRUX_PRIVATE_WINDOW_THEME_SUPPLIER_H_

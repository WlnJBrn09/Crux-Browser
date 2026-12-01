/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/themes/theme_service_factory.h"

#include "crux/browser/themes/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_THEME_SERVICE)
#include "crux/browser/themes/crux_theme_service.h"

#define CRUX_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR \
  using ThemeService = CruxThemeService;
#else
// On Linux ThemeServiceAuraLinux derives from CruxThemeService instead.
// On Android CruxThemeService isn't built at all, see
// crux/browser/themes/sources.gni.
#define CRUX_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR
#endif

#include <chrome/browser/themes/theme_service_factory.cc>

#undef CRUX_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_origin/crux_origin_navigation.h"

#include "crux/browser/skus/skus_service_factory.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"

#if BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/crux_origin/android/crux_origin_settings_launcher_helper.h"
#else
#include "chrome/browser/ui/chrome_pages.h"
#endif

namespace crux_origin {

CruxOriginNavigationDelegate::CruxOriginNavigationDelegate(Profile& profile)
    : profile_(profile) {}

CruxOriginNavigationDelegate::~CruxOriginNavigationDelegate() = default;

void CruxOriginNavigationDelegate::OpenOriginSettings() {
#if !BUILDFLAG(IS_ANDROID)
  chrome::ShowSettingsSubPageForProfile(&*profile_, "origin");
#else
  OpenOriginSettingsForRestart(&*profile_);
#endif
}

mojo::PendingRemote<skus::mojom::SkusService>
CruxOriginNavigationDelegate::GetSkusService() {
  return skus::SkusServiceFactory::GetForContext(&*profile_);
}

}  // namespace crux_origin

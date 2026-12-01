// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"

#include "base/no_destructor.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_selections.h"
#include "content/public/browser/browser_context.h"

// static
CruxShieldsSettingsServiceFactory*
CruxShieldsSettingsServiceFactory::GetInstance() {
  static base::NoDestructor<CruxShieldsSettingsServiceFactory> instance;
  return instance.get();
}

// static
crux_shields::CruxShieldsSettingsService*
CruxShieldsSettingsServiceFactory::GetForProfile(Profile* profile) {
  return static_cast<crux_shields::CruxShieldsSettingsService*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

CruxShieldsSettingsServiceFactory::CruxShieldsSettingsServiceFactory()
    : ProfileKeyedServiceFactory(
          "CruxShieldsSettingsService",
          ProfileSelections::Builder()
              // this should match HostContentSettingsMapFactory
              .WithRegular(ProfileSelection::kOwnInstance)
              .WithGuest(ProfileSelection::kOwnInstance)
              .Build()) {
  DependsOn(HostContentSettingsMapFactory::GetInstance());
}

CruxShieldsSettingsServiceFactory::~CruxShieldsSettingsServiceFactory() =
    default;

std::unique_ptr<KeyedService>
CruxShieldsSettingsServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  auto* profile = Profile::FromBrowserContext(context);
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile);
  CHECK(map);
  return std::make_unique<crux_shields::CruxShieldsSettingsService>(
      *map, g_browser_process->local_state(), profile->GetPrefs());
}

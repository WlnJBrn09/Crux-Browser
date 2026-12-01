// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_SETTINGS_SERVICE_FACTORY_H_
#define CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_SETTINGS_SERVICE_FACTORY_H_

#include <memory>

#include "base/no_destructor.h"
#include "chrome/browser/profiles/profile_keyed_service_factory.h"
#include "components/keyed_service/core/keyed_service.h"
#include "content/public/browser/browser_context.h"

class Profile;

namespace crux_shields {
class CruxShieldsSettingsService;
}

class CruxShieldsSettingsServiceFactory : public ProfileKeyedServiceFactory {
 public:
  static CruxShieldsSettingsServiceFactory* GetInstance();
  static crux_shields::CruxShieldsSettingsService* GetForProfile(
      Profile* profile);

 private:
  friend base::NoDestructor<CruxShieldsSettingsServiceFactory>;

  CruxShieldsSettingsServiceFactory();
  ~CruxShieldsSettingsServiceFactory() override;

  // ProfileKeyedServiceFactory overrides:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
};

#endif  // CRUX_BROWSER_CRUX_SHIELDS_CRUX_SHIELDS_SETTINGS_SERVICE_FACTORY_H_

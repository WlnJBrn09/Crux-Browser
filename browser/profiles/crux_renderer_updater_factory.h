/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_PROFILES_CRUX_RENDERER_UPDATER_FACTORY_H_
#define CRUX_BROWSER_PROFILES_CRUX_RENDERER_UPDATER_FACTORY_H_

#include <memory>

#include "base/no_destructor.h"
#include "chrome/browser/profiles/profile_keyed_service_factory.h"

class Profile;
class CruxRendererUpdater;

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

// Singleton that creates/deletes CruxRendererUpdater as new Profiles are
// created/shutdown.
class CruxRendererUpdaterFactory : public ProfileKeyedServiceFactory {
 public:
  // Returns an instance of the CruxRendererUpdaterFactory singleton.
  static CruxRendererUpdaterFactory* GetInstance();

  // Returns the instance of RendererUpdater for the passed |profile|.
  static CruxRendererUpdater* GetForProfile(Profile* profile);

  CruxRendererUpdaterFactory(const CruxRendererUpdaterFactory&) = delete;
  CruxRendererUpdaterFactory& operator=(const CruxRendererUpdaterFactory&) =
      delete;

 protected:
  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* profile) const override;
  bool ServiceIsCreatedWithBrowserContext() const override;

 private:
  friend base::NoDestructor<CruxRendererUpdaterFactory>;

  CruxRendererUpdaterFactory();
  ~CruxRendererUpdaterFactory() override;
};

#endif  // CRUX_BROWSER_PROFILES_CRUX_RENDERER_UPDATER_FACTORY_H_

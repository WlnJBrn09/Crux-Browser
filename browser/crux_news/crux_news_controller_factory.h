// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_FACTORY_H_
#define CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_FACTORY_H_

#include <memory>

#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "components/keyed_service/content/browser_context_keyed_service_factory.h"
#include "components/keyed_service/core/keyed_service.h"
#include "content/public/browser/browser_context.h"
#include "mojo/public/cpp/bindings/pending_remote.h"

static_assert(BUILDFLAG(ENABLE_CRUX_NEWS));

namespace base {
template <typename T>
class NoDestructor;
}  // namespace base

class Profile;
namespace content {
class BrowserContext;
}

namespace crux_news {

class CruxNewsController;

class CruxNewsControllerFactory : public BrowserContextKeyedServiceFactory {
 public:
  static CruxNewsController* GetForBrowserContext(
      content::BrowserContext* context);
  static mojo::PendingRemote<mojom::CruxNewsController> GetRemoteForProfile(
      Profile* profile);
  static CruxNewsControllerFactory* GetInstance();

  CruxNewsControllerFactory(const CruxNewsControllerFactory&) = delete;
  CruxNewsControllerFactory& operator=(const CruxNewsControllerFactory&) =
      delete;

  bool ServiceIsCreatedWithBrowserContext() const override;

 private:
  friend base::NoDestructor<CruxNewsControllerFactory>;

  CruxNewsControllerFactory();
  ~CruxNewsControllerFactory() override;

  std::unique_ptr<KeyedService> BuildServiceInstanceForBrowserContext(
      content::BrowserContext* context) const override;
  bool ServiceIsNULLWhileTesting() const override;
};

}  // namespace crux_news

#endif  // CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_CONTROLLER_FACTORY_H_

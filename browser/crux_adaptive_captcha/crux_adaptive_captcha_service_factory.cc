/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_adaptive_captcha/crux_adaptive_captcha_service_factory.h"

#include <memory>
#include <string>
#include <utility>

#include "base/memory/raw_ptr.h"
#include "base/no_destructor.h"
#include "crux/components/crux_adaptive_captcha/crux_adaptive_captcha_delegate.h"
#include "crux/components/crux_adaptive_captcha/crux_adaptive_captcha_service.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/storage_partition.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/crux_rewards/rewards_panel_coordinator.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#endif  // !BUILDFLAG(IS_ANDROID)
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

namespace {

class CaptchaDelegate
    : public crux_adaptive_captcha::CruxAdaptiveCaptchaDelegate {
 public:
  explicit CaptchaDelegate(content::BrowserContext* context)
      : context_(context) {}

  bool ShowScheduledCaptcha(const std::string& payment_id,
                            const std::string& captcha_id) override {
#if BUILDFLAG(IS_ANDROID)
    return true;
#elif BUILDFLAG(ENABLE_CRUX_REWARDS)
    // Because this is triggered from the adaptive captcha tooltip, this call
    // isn't associated with any particular `Browser` instance and we can use
    // the last active browser for this profile.
    auto* profile = Profile::FromBrowserContext(context_);
    auto* browser =
        ProfileBrowserCollection::GetForProfile(profile)->FindTabbedBrowser();
    if (!browser) {
      return false;
    }
    auto* coordinator = crux_rewards::RewardsPanelCoordinator::From(browser);
    if (!coordinator) {
      return false;
    }
    return coordinator->OpenRewardsPanel();
#else
    return false;
#endif
  }

 private:
  raw_ptr<content::BrowserContext> context_ = nullptr;
};

}  // namespace

namespace crux_adaptive_captcha {

// static
CruxAdaptiveCaptchaServiceFactory*
CruxAdaptiveCaptchaServiceFactory::GetInstance() {
  static base::NoDestructor<CruxAdaptiveCaptchaServiceFactory> instance;
  return instance.get();
}

// static
CruxAdaptiveCaptchaService* CruxAdaptiveCaptchaServiceFactory::GetForProfile(
    Profile* profile) {
  if (!profile->IsRegularProfile()) {
    return nullptr;
  }

  return static_cast<CruxAdaptiveCaptchaService*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

CruxAdaptiveCaptchaServiceFactory::CruxAdaptiveCaptchaServiceFactory()
    : BrowserContextKeyedServiceFactory(
          "CruxAdaptiveCaptchaService",
          BrowserContextDependencyManager::GetInstance()) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  DependsOn(crux_rewards::RewardsServiceFactory::GetInstance());
#endif
}

CruxAdaptiveCaptchaServiceFactory::~CruxAdaptiveCaptchaServiceFactory() =
    default;

std::unique_ptr<KeyedService>
CruxAdaptiveCaptchaServiceFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  auto url_loader_factory = context->GetDefaultStoragePartition()
                                ->GetURLLoaderFactoryForBrowserProcess();
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  auto* rewards_service = crux_rewards::RewardsServiceFactory::GetForProfile(
      Profile::FromBrowserContext(context));
  if (!rewards_service) {
    return nullptr;
  }
#endif
  return std::make_unique<CruxAdaptiveCaptchaService>(
      user_prefs::UserPrefs::Get(context), std::move(url_loader_factory),
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      rewards_service,
#endif
      std::make_unique<CaptchaDelegate>(context));
}

}  // namespace crux_adaptive_captcha

/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_rewards/rewards_page_top_ui.h"

#include <utility>

#include "base/check.h"
#include "base/check_deref.h"
#include "crux/browser/crux_adaptive_captcha/crux_adaptive_captcha_service_factory.h"
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/browser/crux_rewards/rewards_tab_helper.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_page_data_source.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_page_handler.h"
#include "crux/browser/ui/webui/crux_rewards/rewards_web_ui_utils.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_tabstrip.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "content/public/common/url_constants.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/ads_service_factory.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

using crux_adaptive_captcha::CruxAdaptiveCaptchaServiceFactory;

namespace crux_rewards {

namespace {

class RewardsPageBubbleDelegate : public RewardsPageHandler::BubbleDelegate {
 public:
  RewardsPageBubbleDelegate(
      base::WeakPtr<Profile> profile,
      base::WeakPtr<TopChromeWebUIController::Embedder> embedder)
      : profile_(profile), embedder_(embedder) {}

  void ShowUI() override {
    if (embedder_) {
      embedder_->ShowUI();
    }
  }

  void OpenTab(const std::string& url) override {
    GURL target_url(url);
    if (!target_url.is_valid() || !profile_) {
      return;
    }
    if (auto* browser = ProfileBrowserCollection::GetForProfile(profile_.get())
                            ->GetLastActiveBrowser()) {
      chrome::AddTabAt(browser, target_url, -1, true);
    }
  }

  std::string GetPublisherIdForActiveTab() override {
    if (!profile_) {
      return "";
    }
    if (auto* browser = ProfileBrowserCollection::GetForProfile(profile_.get())
                            ->GetLastActiveBrowser()) {
      if (auto* tab = browser->GetTabStripModel()->GetActiveTab()) {
        return CHECK_DEREF(RewardsTabHelper::From(tab)).GetPublisherIdForTab();
      }
    }
    return "";
  }

 private:
  base::WeakPtr<Profile> profile_;
  base::WeakPtr<TopChromeWebUIController::Embedder> embedder_;
};

}  // namespace

RewardsPageTopUI::RewardsPageTopUI(content::WebUI* web_ui)
    : TopChromeWebUIController(web_ui) {
  CreateAndAddRewardsPageDataSource(*web_ui, kRewardsPageTopHost);
}

RewardsPageTopUI::~RewardsPageTopUI() = default;

void RewardsPageTopUI::BindInterface(
    mojo::PendingReceiver<mojom::RewardsPageHandler> receiver) {
  auto* profile = Profile::FromWebUI(web_ui());
  CHECK(profile);

  auto bubble_delegate = std::make_unique<RewardsPageBubbleDelegate>(
      profile->GetWeakPtr(), embedder());

  handler_ = std::make_unique<RewardsPageHandler>(
      std::move(receiver), std::move(bubble_delegate),
      RewardsServiceFactory::GetForProfile(profile),
#if BUILDFLAG(ENABLE_CRUX_ADS)
      crux_ads::AdsServiceFactory::GetForProfile(profile),
#else
      nullptr,
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
      CruxAdaptiveCaptchaServiceFactory::GetForProfile(profile),
      profile->GetPrefs());
}

WEB_UI_CONTROLLER_TYPE_IMPL(RewardsPageTopUI)

RewardsPageTopUIConfig::RewardsPageTopUIConfig()
    : DefaultTopChromeWebUIConfig(content::kChromeUIScheme,
                                  kRewardsPageTopHost) {}

bool RewardsPageTopUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  return !ShouldBlockRewardsWebUI(browser_context, GURL(kRewardsPageTopURL));
}

bool RewardsPageTopUIConfig::ShouldAutoResizeHost() {
  return true;
}

}  // namespace crux_rewards

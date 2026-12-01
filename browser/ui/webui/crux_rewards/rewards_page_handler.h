/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_HANDLER_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/mojom/rewards_page.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

class PrefService;

namespace crux_adaptive_captcha {
class CruxAdaptiveCaptchaService;
}

namespace crux_ads {
class AdsService;
}

namespace crux_rewards {

class RewardsService;

// The WebUI handler for messages originating from the Rewards page.
class RewardsPageHandler : public mojom::RewardsPageHandler {
 public:
  // An optional helper that can be supplied by WebUI controller to allow
  // the WebUI application to execute bubble actions.
  class BubbleDelegate {
   public:
    virtual ~BubbleDelegate() = default;
    virtual void ShowUI() = 0;
    virtual void OpenTab(const std::string& url) = 0;
    virtual std::string GetPublisherIdForActiveTab() = 0;
  };

  RewardsPageHandler(
      mojo::PendingReceiver<mojom::RewardsPageHandler> receiver,
      std::unique_ptr<BubbleDelegate> bubble_delegate,
      RewardsService* rewards_service,
      crux_ads::AdsService* ads_service,
      crux_adaptive_captcha::CruxAdaptiveCaptchaService* captcha_service,
      PrefService* prefs);

  ~RewardsPageHandler() override;

  // mojom::RewardsPageHandler:
  void SetRewardsPage(mojo::PendingRemote<mojom::RewardsPage> page) override;
  void OnPageReady() override;
  void OpenTab(const std::string& url) override;
  void GetPluralString(const std::string& key,
                       int32_t count,
                       GetPluralStringCallback callback) override;
  void NotifyRewardsPageView() override;
  void GetRewardsParameters(GetRewardsParametersCallback callback) override;
  void GetAvailableCountries(GetAvailableCountriesCallback callback) override;
  void GetRewardsPaymentId(GetRewardsPaymentIdCallback callback) override;
  void GetCountryCode(GetCountryCodeCallback callback) override;
  void GetExternalWallet(GetExternalWalletCallback callback) override;
  void GetExternalWalletProviders(
      GetExternalWalletProvidersCallback callback) override;
  void GetAvailableBalance(GetAvailableBalanceCallback callback) override;
  void GetTermsOfServiceUpdateRequired(
      GetTermsOfServiceUpdateRequiredCallback callback) override;
  void AcceptTermsOfServiceUpdate(
      AcceptTermsOfServiceUpdateCallback callback) override;
  void GetSelfCustodyProviderInvites(
      GetSelfCustodyProviderInvitesCallback callback) override;
  void GetSelfCustodyInviteDismissed(
      GetSelfCustodyInviteDismissedCallback callback) override;
  void DismissSelfCustodyInvite(
      DismissSelfCustodyInviteCallback callback) override;
  void GetPublisherIdForActiveTab(
      GetPublisherIdForActiveTabCallback callback) override;
  void RefreshPublisher(const std::string& publisher_id,
                        RefreshPublisherCallback callback) override;
  void GetPublisherInfo(const std::string& publisher_id,
                        GetPublisherInfoCallback callback) override;
  void GetPublisherBanner(const std::string& publisher_id,
                          GetPublisherBannerCallback callback) override;
  void GetRecurringContributions(
      GetRecurringContributionsCallback callback) override;
  void RemoveRecurringContribution(
      const std::string& creator_id,
      RemoveRecurringContributionCallback callback) override;
  void GetAdsSettings(GetAdsSettingsCallback callback) override;
  void GetAdsStatement(GetAdsStatementCallback callback) override;
  void GetAdsHistory(GetAdsHistoryCallback callback) override;
  void SetAdTypeEnabled(crux_ads::mojom::AdType ad_type,
                        bool enabled,
                        SetAdTypeEnabledCallback callback) override;
  void SetNotificationAdsPerHour(
      int32_t ads_per_hour,
      SetNotificationAdsPerHourCallback callback) override;
  void SetAdsSubdivision(const std::string& subdivision,
                         SetAdsSubdivisionCallback callback) override;
  void ToggleAdLike(crux_ads::mojom::ReactionInfoPtr mojom_reaction,
                    ToggleAdLikeCallback callback) override;
  void ToggleAdDislike(crux_ads::mojom::ReactionInfoPtr mojom_reaction,
                       ToggleAdDislikeCallback callback) override;
  void ToggleAdInappropriate(crux_ads::mojom::ReactionInfoPtr mojom_reaction,
                             ToggleAdInappropriateCallback callback) override;
  void GetRewardsNotifications(
      GetRewardsNotificationsCallback callback) override;
  void ClearRewardsNotification(
      const std::string& id,
      ClearRewardsNotificationCallback callback) override;
  void EnableRewards(const std::string& country_code,
                     EnableRewardsCallback callback) override;
  void SetWebDiscoveryProjectEnabled(
      bool enabled,
      SetWebDiscoveryProjectEnabledCallback callback) override;
  void BeginExternalWalletLogin(
      const std::string& provider,
      BeginExternalWalletLoginCallback callback) override;
  void ConnectExternalWallet(
      const std::string& provider,
      const base::flat_map<std::string, std::string>& args,
      ConnectExternalWalletCallback callback) override;
  void SendContribution(const std::string& creator_id,
                        double amount,
                        bool recurring,
                        SendContributionCallback callback) override;
  void GetCaptchaInfo(GetCaptchaInfoCallback callback) override;
  void OnCaptchaResult(bool success, OnCaptchaResultCallback callback) override;
  void FetchUICards(FetchUICardsCallback callback) override;
  void ResetRewards(ResetRewardsCallback callback) override;
  void RecordOfferView(RecordOfferViewCallback callback) override;
  void RecordOfferClick(RecordOfferClickCallback callback) override;
  void RecordNewTabOnboardingClick(
      RecordNewTabOnboardingClickCallback callback) override;

 private:
  class UpdateObserver;
  enum class UpdateSource { kAds, kRewards };
  void OnUpdate(UpdateSource update_source);

  mojo::Receiver<mojom::RewardsPageHandler> receiver_;
  mojo::Remote<mojom::RewardsPage> page_;
  std::unique_ptr<BubbleDelegate> bubble_delegate_;
  std::unique_ptr<UpdateObserver> update_observer_;
  raw_ptr<RewardsService> rewards_service_ = nullptr;
  raw_ptr<crux_ads::AdsService> ads_service_ = nullptr;
  raw_ptr<crux_adaptive_captcha::CruxAdaptiveCaptchaService>
      captcha_service_ = nullptr;
  raw_ptr<PrefService> prefs_ = nullptr;
};

}  // namespace crux_rewards

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_HANDLER_H_

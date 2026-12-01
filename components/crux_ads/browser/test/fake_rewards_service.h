/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_REWARDS_SERVICE_H_
#define CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_REWARDS_SERVICE_H_

#include "crux/components/crux_rewards/content/rewards_notification_service.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/mojom/rewards.mojom-forward.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "base/containers/flat_map.h"
#include "crux/components/crux_rewards/content/rewards_service.h"

namespace crux_ads::test {

// Minimal stub implementation of `crux_rewards::RewardsService` for unit
// tests. All methods are no-ops or immediately run their callbacks with safe
// default values. Only `GetRewardsWallet` matters for `AdsServiceImpl`
// initialization; it returns `nullptr` (no wallet) by default.
class FakeRewardsService : public crux_rewards::RewardsService {
 public:
  FakeRewardsService();

  FakeRewardsService(const FakeRewardsService&) = delete;
  FakeRewardsService& operator=(const FakeRewardsService&) = delete;

  ~FakeRewardsService() override;

  // crux_rewards::RewardsService:
  bool IsInitialized() override;
  void CreateRewardsWallet(const std::string& country,
                           CreateRewardsWalletCallback callback) override;
  std::string GetCountryCode() const override;
  void GetUserType(base::OnceCallback<void(crux_rewards::mojom::UserType)>
                       callback) override;
  bool IsTermsOfServiceUpdateRequired() override;
  void AcceptTermsOfServiceUpdate() override;
  void GetAvailableCountries(
      GetAvailableCountriesCallback callback) const override;
  void GetRewardsParameters(
      crux_rewards::GetRewardsParametersCallback callback) override;
  void FetchUICards(FetchUICardsCallback callback) override;
  void GetActivityInfoList(
      uint32_t start,
      uint32_t limit,
      crux_rewards::mojom::ActivityInfoFilterPtr filter,
      crux_rewards::GetPublisherInfoListCallback callback) override;
  void GetPublishersVisitedCount(
      base::OnceCallback<void(int)> callback) override;
  void GetExcludedList(
      crux_rewards::GetPublisherInfoListCallback callback) override;
  void RestorePublishers() override;
  void GetReconcileStamp(
      crux_rewards::GetReconcileStampCallback callback) override;
  void GetPublisherMinVisitTime(
      crux_rewards::GetPublisherMinVisitTimeCallback callback) override;
  void SetPublisherMinVisitTime(int duration_in_seconds) const override;
  void GetPublisherMinVisits(
      crux_rewards::GetPublisherMinVisitsCallback callback) override;
  void SetPublisherMinVisits(int visits) const override;
  void GetBalanceReport(
      uint32_t month,
      uint32_t year,
      crux_rewards::GetBalanceReportCallback callback) override;
  void NotifyPublisherPageVisit(
      crux_rewards::mojom::VisitDataPtr visit_data) override;
  void NotifyPublisherPageVisit(uint64_t tab_id,
                                const std::string& url) override;
  void GetPublisherBanner(
      const std::string& publisher_id,
      crux_rewards::GetPublisherBannerCallback callback) override;
  void OnTip(const std::string& publisher_key,
             double amount,
             bool recurring,
             crux_rewards::OnTipCallback callback) override;
  void RemoveRecurringTip(const std::string& publisher_key) override;
  void SendContribution(const std::string& publisher_id,
                        double amount,
                        bool set_monthly,
                        base::OnceCallback<void(bool)> callback) override;
  void GetRecurringTips(
      crux_rewards::GetRecurringTipsCallback callback) override;
  void GetOneTimeTips(crux_rewards::GetOneTimeTipsCallback callback) override;
  void SetPublisherExclude(const std::string& publisher_key,
                           bool exclude) override;
  crux_rewards::RewardsNotificationService* GetNotificationService()
      const override;
  void GetRewardsInternalsInfo(
      crux_rewards::GetRewardsInternalsInfoCallback callback) override;
  void RefreshPublisher(
      const std::string& publisher_key,
      crux_rewards::RefreshPublisherCallback callback) override;
  void SaveRecurringTip(const std::string& publisher_key,
                        double amount,
                        crux_rewards::OnTipCallback callback) override;
  const crux_rewards::RewardsNotificationService::RewardsNotificationsMap&
  GetAllNotifications() override;
  void IsPublisherRegistered(const std::string& publisher_id,
                             base::OnceCallback<void(bool)> callback) override;
  void GetPublisherInfo(
      const std::string& publisher_key,
      crux_rewards::GetPublisherInfoCallback callback) override;
  void GetPublisherPanelInfo(
      const std::string& publisher_key,
      crux_rewards::GetPublisherInfoCallback callback) override;
  void SavePublisherInfo(
      uint64_t window_id,
      crux_rewards::mojom::PublisherInfoPtr publisher_info,
      crux_rewards::SavePublisherInfoCallback callback) override;
  void GetShareURL(const base::flat_map<std::string, std::string>& args,
                   crux_rewards::GetShareURLCallback callback) override;
  void FetchBalance(crux_rewards::FetchBalanceCallback callback) override;
  void GetExternalWallet(
      crux_rewards::GetExternalWalletCallback callback) override;
  std::string GetExternalWalletType() const override;
  std::vector<std::string> GetExternalWalletProviders() const override;
  void BeginExternalWalletLogin(
      const std::string& wallet_type,
      BeginExternalWalletLoginCallback callback) override;
  void ConnectExternalWallet(
      const std::string& path,
      const std::string& query,
      crux_rewards::ConnectExternalWalletCallback callback) override;
  void ConnectExternalWallet(
      const std::string& provider,
      const base::flat_map<std::string, std::string>& args,
      crux_rewards::ConnectExternalWalletCallback callback) override;
  void GetAllContributions(
      crux_rewards::GetAllContributionsCallback callback) override;
  void WriteDiagnosticLog(const std::string& file,
                          int line,
                          int verbose_level,
                          const std::string& message) override;
  void LoadDiagnosticLog(
      int num_lines,
      crux_rewards::LoadDiagnosticLogCallback callback) override;
  void ClearDiagnosticLog(
      crux_rewards::ClearDiagnosticLogCallback callback) override;
  void CompleteReset(crux_rewards::SuccessCallback callback) override;
  void GetEventLogs(crux_rewards::GetEventLogsCallback callback) override;
  void GetRewardsWallet(
      crux_rewards::GetRewardsWalletCallback callback) override;
  void GetEnvironment(crux_rewards::GetEnvironmentCallback callback) override;
  crux_rewards::p3a::ConversionMonitor* GetP3AConversionMonitor() override;
  void OnRewardsPageShown() override;

  // Records the `num_lines` most recently passed to `LoadDiagnosticLog`.
  std::optional<int> last_load_diagnostic_log_num_lines() const {
    return last_load_diagnostic_log_num_lines_;
  }

 private:
  std::optional<int> last_load_diagnostic_log_num_lines_;
};

}  // namespace crux_ads::test

#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#endif  // CRUX_COMPONENTS_CRUX_ADS_BROWSER_TEST_FAKE_REWARDS_SERVICE_H_

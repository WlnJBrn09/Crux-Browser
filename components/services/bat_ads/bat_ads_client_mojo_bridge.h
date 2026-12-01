/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_CLIENT_MOJO_BRIDGE_H_
#define CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_CLIENT_MOJO_BRIDGE_H_

#include <optional>
#include <string>

#include "base/containers/flat_map.h"
#include "base/values.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client.h"
#include "crux/components/services/bat_ads/bat_ads_client_notifier_impl.h"
#include "crux/components/services/bat_ads/public/interfaces/bat_ads.mojom.h"
#include "mojo/public/cpp/bindings/associated_remote.h"
#include "mojo/public/cpp/bindings/pending_associated_remote.h"

namespace crux_ads {
class AdsClientNotifierObserver;
}  // namespace crux_ads

namespace bat_ads {

class BatAdsClientMojoBridge final : public crux_ads::AdsClient {
 public:
  explicit BatAdsClientMojoBridge(
      mojo::PendingAssociatedRemote<mojom::BatAdsClient>
          bat_ads_client_pending_associated_remote,
      mojo::PendingReceiver<mojom::BatAdsClientNotifier>
          bat_ads_client_notifier_pending_receiver);

  BatAdsClientMojoBridge(const BatAdsClientMojoBridge&) = delete;
  BatAdsClientMojoBridge& operator=(const BatAdsClientMojoBridge&) = delete;

  ~BatAdsClientMojoBridge() override;

  // crux_ads::AdsClient:
  void AddObserver(crux_ads::AdsClientNotifierObserver* observer) override;
  void RemoveObserver(crux_ads::AdsClientNotifierObserver* observer) override;
  void NotifyPendingObservers() override;

  bool IsNetworkConnectionAvailable() const override;

  bool IsBrowserActive() const override;
  bool IsBrowserInFullScreenMode() const override;

  bool CanShowNotificationAds() const override;
  bool CanShowNotificationAdsWhileBrowserIsBackgrounded() const override;
  void ShowNotificationAd(crux_ads::mojom::NotificationAdInfoPtr ad) override;
  void CloseNotificationAd(const std::string& placement_id) override;

  void GetSiteHistory(int max_count,
                      int days_ago,
                      crux_ads::GetSiteHistoryCallback callback) override;

  void UrlRequest(crux_ads::mojom::UrlRequestInfoPtr mojom_url_request,
                  crux_ads::UrlRequestCallback callback) override;

  void Save(const std::string& name,
            const std::string& value,
            crux_ads::ResultCallback callback) override;
  void Remove(const std::string& name,
              crux_ads::ResultCallback callback) override;
  void Load(const std::string& name, crux_ads::LoadCallback callback) override;

  void LoadResourceComponent(const std::string& id,
                             int version,
                             crux_ads::LoadResourceComponentCallback callback) override;

  void ShowScheduledCaptcha(const std::string& payment_id,
                            const std::string& captcha_id) override;

  bool FindProfilePref(const std::string& path) const override;
  std::optional<base::Value> GetProfilePref(const std::string& path) override;
  void SetProfilePref(const std::string& path, base::Value value) override;
  void ClearProfilePref(const std::string& path) override;
  bool HasProfilePrefPath(const std::string& path) const override;

  bool FindLocalStatePref(const std::string& path) const override;
  std::optional<base::Value> GetLocalStatePref(
      const std::string& path) override;
  void SetLocalStatePref(const std::string& path, base::Value value) override;
  void ClearLocalStatePref(const std::string& path) override;
  bool HasLocalStatePrefPath(const std::string& path) const override;

  base::DictValue GetVirtualPrefs() const override;

  void Log(const char* file,
           int line,
           int verbose_level,
           const std::string& message) override;

 private:
  std::optional<base::Value> CachedProfilePrefValue(
      const std::string& path) const;
  std::optional<base::Value> CachedLocalStatePrefValue(
      const std::string& path) const;

  base::flat_map</*path=*/std::string, /*value=*/base::Value>
      cached_profile_prefs_;
  base::flat_map</*path=*/std::string, /*value=*/base::Value>
      cached_local_state_prefs_;

  mojo::AssociatedRemote<mojom::BatAdsClient> bat_ads_client_associated_remote_;
  BatAdsClientNotifierImpl bat_ads_client_notifier_impl_;
};

}  // namespace bat_ads

#endif  // CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_CLIENT_MOJO_BRIDGE_H_

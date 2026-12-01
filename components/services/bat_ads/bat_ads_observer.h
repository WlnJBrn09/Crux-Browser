/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_OBSERVER_H_
#define CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_OBSERVER_H_

#include "crux/components/crux_ads/core/public/ads_observer.h"
#include "crux/components/services/bat_ads/public/interfaces/bat_ads.mojom.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/remote.h"

namespace bat_ads {

class BatAdsObserver : public crux_ads::AdsObserver {
 public:
  explicit BatAdsObserver(mojo::PendingRemote<mojom::BatAdsObserver>
                              bat_ads_observer_pending_remote);

  BatAdsObserver(const BatAdsObserver&) = delete;
  BatAdsObserver& operator=(const BatAdsObserver&) = delete;

  ~BatAdsObserver() override;

  void OnAdRewardsDidChange() override;

  void OnBrowserUpgradeRequiredToServeAds() override;

  void OnIneligibleWalletToServeAds() override;

  void OnRemindUser(
      crux_ads::mojom::ReminderType mojom_reminder_type) override;

 private:
  mojo::Remote<mojom::BatAdsObserver> bat_ads_observer_remote_;
};

}  // namespace bat_ads

#endif  // CRUX_COMPONENTS_SERVICES_BAT_ADS_BAT_ADS_OBSERVER_H_

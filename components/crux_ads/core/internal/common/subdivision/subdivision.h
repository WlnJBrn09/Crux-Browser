/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_H_

#include <memory>
#include <string>

#include "base/observer_list.h"
#include "base/scoped_observation.h"
#include "crux/components/crux_ads/core/internal/common/subdivision/subdivision_observer.h"
#include "crux/components/crux_ads/core/internal/common/subdivision/url_request/subdivision_url_request_delegate.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client_notifier_observer.h"

namespace crux_ads {

class AdsClient;
class SubdivisionUrlRequest;

class Subdivision final : public AdsClientNotifierObserver,
                          public SubdivisionUrlRequestDelegate {
 public:
  Subdivision();

  Subdivision(const Subdivision&) = delete;
  Subdivision& operator=(const Subdivision&) = delete;

  ~Subdivision() override;

  void AddObserver(SubdivisionObserver* observer);
  void RemoveObserver(SubdivisionObserver* observer);

 private:
  void Initialize();

  void MaybeRequireSubdivision();
  void InitializeSubdivisionUrlRequest();
  void ShutdownSubdivisionUrlRequest();

  void MaybePeriodicallyFetchSubdivision();

  void NotifyDidUpdateSubdivision(const std::string& subdivision);

  // AdsClientNotifierObserver:
  void OnNotifyDidInitializeAds() override;
  void OnNotifyPrefDidChange(const std::string& path) override;

  // SubdivisionUrlRequestDelegate:
  void OnDidFetchSubdivision(const std::string& subdivision) override;

  base::ObserverList<SubdivisionObserver> observers_;

  base::ScopedObservation<AdsClient, AdsClientNotifierObserver>
      ads_client_observation_{this};

  std::unique_ptr<SubdivisionUrlRequest> subdivision_url_request_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_SUBDIVISION_SUBDIVISION_H_

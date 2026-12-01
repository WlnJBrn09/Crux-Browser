/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/account/user_rewards/user_rewards_util.h"

#include "base/scoped_observation.h"
#include "crux/components/crux_ads/core/internal/account/issuers/issuers_info.h"
#include "crux/components/crux_ads/core/internal/account/issuers/issuers_util.h"
#include "crux/components/crux_ads/core/internal/account/issuers/test/issuers_test_util.h"
#include "crux/components/crux_ads/core/internal/ads_client/ads_client_util.h"
#include "crux/components/crux_ads/core/internal/ads_client/test/ads_client_notifier_observer_mock.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client.h"
#include "crux/components/crux_ads/core/public/ads_client/ads_client_notifier_observer.h"
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"

// pnpm test crux_unit_tests --filter=CruxAds

namespace crux_ads {

class CruxAdsUserRewardsUtilTest : public test::TestBase {
 protected:
  void SetUp() override {
    test::TestBase::SetUp();

    observation_.Observe(&GetAdsClient());
  }

  AdsClientNotifierObserverMock ads_client_notifier_observer_mock_;
  base::ScopedObservation<AdsClient, AdsClientNotifierObserver> observation_{
      &ads_client_notifier_observer_mock_};
};

TEST_F(CruxAdsUserRewardsUtilTest, UpdateIssuers) {
  // Arrange
  EXPECT_CALL(ads_client_notifier_observer_mock_,
              OnNotifyPrefDidChange(prefs::kIssuerPing));
  EXPECT_CALL(ads_client_notifier_observer_mock_,
              OnNotifyPrefDidChange(prefs::kIssuers));

  const IssuersInfo issuers = test::BuildIssuers();

  // Act
  UpdateIssuers(issuers);

  // Assert
  EXPECT_TRUE(HasIssuers());
}

TEST_F(CruxAdsUserRewardsUtilTest, DoNotUpdateIfIssuersHasNotChanged) {
  // Arrange
  test::BuildAndSetIssuers();

  EXPECT_CALL(ads_client_notifier_observer_mock_,
              OnNotifyPrefDidChange(prefs::kIssuerPing))
      .Times(0);
  EXPECT_CALL(ads_client_notifier_observer_mock_,
              OnNotifyPrefDidChange(prefs::kIssuers))
      .Times(0);

  const IssuersInfo issuers = test::BuildIssuers();

  // Act
  UpdateIssuers(issuers);

  // Assert
  EXPECT_TRUE(HasIssuers());
}

}  // namespace crux_ads

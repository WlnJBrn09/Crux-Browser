/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_CONVERSIONS_TEST_BASE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_CONVERSIONS_TEST_BASE_H_

#include <memory>

#include "base/functional/callback.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/actions/conversion_action_types.h"
#include "crux/components/crux_ads/core/internal/user_engagement/conversions/test/conversions_observer_mock.h"

namespace crux_ads {

class Conversions;
struct AdInfo;
namespace test {

class CruxAdsConversionsTestBase : public TestBase {
 public:
  CruxAdsConversionsTestBase(const CruxAdsConversionsTestBase&) = delete;
  CruxAdsConversionsTestBase& operator=(const CruxAdsConversionsTestBase&) =
      delete;

  ~CruxAdsConversionsTestBase() override;

  // TestBase:
  void SetUp() override;
  void TearDown() override;

 protected:
  CruxAdsConversionsTestBase();

  void VerifyOnDidConvertAdExpectation(
      const AdInfo& ad,
      ConversionActionType action_type,
      base::OnceClosure did_convert_ad_closure);

  void VerifyOnDidNotConvertAdExpectation();


  std::unique_ptr<Conversions> conversions_;

  ConversionsObserverMock conversions_observer_mock_;
};

}  // namespace test

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_CONVERSIONS_CONVERSIONS_TEST_BASE_H_

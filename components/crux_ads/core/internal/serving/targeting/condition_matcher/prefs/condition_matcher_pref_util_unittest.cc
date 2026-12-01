/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/prefs/condition_matcher_pref_util.h"

#include "base/containers/span.h"
#include "base/time/time.h"
#include "base/values.h"
#include "crux/components/crux_ads/core/internal/ads_client/ads_client_util.h"
#include "crux/components/crux_ads/core/internal/common/test/local_state_pref_registry_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_registry_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConditionMatcherPrefUtilTest : public test::TestBase {};

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       GetBooleanProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileBooleanPref("boolean", true);

  // Act & Assert
  EXPECT_EQ("1", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                           "boolean"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       GetIntegerProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileIntegerPref("integer", 123);

  // Act & Assert
  EXPECT_EQ("123", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                             "integer"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       GetDoubleProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileDoublePref("double", 1.23);

  // Act & Assert
  EXPECT_EQ("1.23", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                              "double"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       GetStringProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileStringPref("string", "foo");

  // Act & Assert
  EXPECT_EQ("foo", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                             "string"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       GetBooleanLocalStatePrefValueAsString) {
  // Arrange
  test::RegisterLocalStateBooleanPref("boolean", true);

  // Act & Assert
  EXPECT_EQ("1", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                           "boolean"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest, GetVirtualPrefValueAsString) {
  // Arrange
  const base::DictValue virtual_prefs =
      base::DictValue().Set("[virtual]:foo", 42);

  // Act & Assert
  EXPECT_EQ("42", MaybeGetPrefValueAsString(virtual_prefs, "[virtual]:foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       DoNotGetDictProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileDictPref("dict", base::DictValue().Set("key", "bar"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(), "dict"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       DoNotGetBinaryVirtualPrefValueAsString) {
  // Arrange
  const base::DictValue virtual_prefs = base::DictValue().Set(
      "[virtual]:foo",
      base::Value(base::span<const uint8_t>({0x48, 0x65, 0x6C, 0x6C, 0x6F})));

  // Act & Assert
  EXPECT_FALSE(MaybeGetPrefValueAsString(virtual_prefs, "[virtual]:foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       DoNotGetListProfilePrefValueAsString) {
  // Arrange
  test::RegisterProfileListPref("list", base::ListValue().Append("foo"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(), "list"));
}

TEST_F(
    CruxAdsConditionMatcherPrefUtilTest,
    GetListProfilePrefValueAsStringWithTimePeriodStorageKeywordPathComponent) {
  // Arrange
  test::RegisterProfileListPref(
      "list",
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 5.0)));

  // Act & Assert
  EXPECT_EQ("8", MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                           "list|time_period_storage"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest,
       DoNotGetListProfilePrefValueAsStringWithUnknownKeywordPathComponent) {
  // Arrange
  test::RegisterProfileListPref("list", base::ListValue().Append("foo"));

  // Act & Assert
  EXPECT_FALSE(MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(),
                                         "list|invalid"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilTest, DoNotGetUnknownPrefValueAsString) {
  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(), "foo.bar"));
  EXPECT_FALSE(MaybeGetPrefValueAsString(GetAdsClient().GetVirtualPrefs(), ""));
}

}  // namespace crux_ads

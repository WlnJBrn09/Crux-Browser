/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/internal/serving/targeting/condition_matcher/prefs/internal/condition_matcher_pref_util_internal.h"

#include "base/containers/span.h"
#include "base/time/time.h"
#include "crux/components/crux_ads/core/internal/ads_client/ads_client_util.h"
#include "crux/components/crux_ads/core/internal/common/test/local_state_pref_registry_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/profile_pref_registry_test_util.h"
#include "crux/components/crux_ads/core/internal/common/test/test_base.h"
#include "crux/components/crux_ads/core/internal/common/test/time_test_util.h"

// pnpm test crux_unit_tests --filter=CruxAds*

namespace crux_ads {

class CruxAdsConditionMatcherPrefUtilInternalTest : public test::TestBase {};

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotConvertNoneValueTypeToString) {
  // Act & Assert
  EXPECT_FALSE(MaybeToString(base::Value()));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, BooleanValueTypeToString) {
  // Act & Assert
  EXPECT_EQ("0", MaybeToString(base::Value(false)));
  EXPECT_EQ("1", MaybeToString(base::Value(true)));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, IntegerValueTypeToString) {
  // Act & Assert
  EXPECT_EQ("123", MaybeToString(base::Value(123)));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, DoubleValueTypeToString) {
  // Act & Assert
  EXPECT_EQ("1.23", MaybeToString(base::Value(1.23)));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, StringValueTypeToString) {
  // Act & Assert
  EXPECT_EQ("123", MaybeToString(base::Value("123")));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotConvertDictValueTypeToString) {
  // Act & Assert
  EXPECT_FALSE(MaybeToString(base::Value(base::DictValue().Set("foo", "bar"))));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotConvertListValueTypeToString) {
  // Act & Assert
  EXPECT_FALSE(MaybeToString(base::Value(base::ListValue().Append("foo"))));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListVirtualPrefValueWithEntriesWithinDuration) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set(
        "[virtual]:foo",
        base::DictValue().Set(
            "bar",
            base::ListValue()
                .Append(base::DictValue()
                            .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                            .Set("value", 3.0))
                .Append(base::DictValue()
                            .Set("day",
                                 test::DistantPast().InSecondsFSinceUnixEpoch())
                            .Set("value", 7.0))));
  });

  // Act & Assert
  EXPECT_EQ(base::Value(3.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "[virtual]:foo|bar|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListVirtualPrefValueWithNoEntriesWithinDuration) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set(
        "[virtual]:foo",
        base::DictValue().Set(
            "bar",
            base::ListValue().Append(
                base::DictValue()
                    .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                    .Set("value", 7.0))));
  });

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "[virtual]:foo|bar|time_period_storage=7d"));
}

TEST_F(
    CruxAdsConditionMatcherPrefUtilInternalTest,
    GetTimePeriodStorageListVirtualPrefValueWithEntriesWithinDefaultDuration) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set(
        "[virtual]:foo",
        base::DictValue().Set(
            "bar",
            base::ListValue()
                .Append(base::DictValue()
                            .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                            .Set("value", 3.0))
                .Append(base::DictValue()
                            .Set("day",
                                 test::DistantPast().InSecondsFSinceUnixEpoch())
                            .Set("value", 7.0))));
  });

  // Act & Assert
  EXPECT_EQ(base::Value(10.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "[virtual]:foo|bar|time_period_storage"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListProfilePrefValueWithEntriesWithinDuration) {
  // Arrange
  test::RegisterProfileListPref(
      "list",
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(
              base::DictValue()
                  .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                  .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(3.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(
    CruxAdsConditionMatcherPrefUtilInternalTest,
    GetTimePeriodStorageListProfilePrefValueWithEntriesWithinDefaultDuration) {
  // Arrange
  test::RegisterProfileListPref(
      "list",
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(
              base::DictValue()
                  .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                  .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(10.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListProfilePrefValueWithNoEntriesWithinDuration) {
  // Arrange
  test::RegisterProfileListPref(
      "list",
      base::ListValue().Append(
          base::DictValue()
              .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
              .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListLocalStatePrefValueWithEntriesWithinDuration) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list",
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(
              base::DictValue()
                  .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                  .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(3.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetTimePeriodStorageListLocalStatePrefValueWithNoEntriesWithinDuration) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list",
      base::ListValue().Append(
          base::DictValue()
              .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
              .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(
    CruxAdsConditionMatcherPrefUtilInternalTest,
    GetTimePeriodStorageListLocalStatePrefValueWithEntriesWithinDefaultDuration) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list",
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(
              base::DictValue()
                  .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                  .Set("value", 7.0)));

  // Act & Assert
  EXPECT_EQ(base::Value(10.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetEmptyTimePeriodStorageListProfilePrefValue) {
  // Arrange
  test::RegisterProfileListPref("list", base::ListValue());

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetEmptyTimePeriodStorageListLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateListPref("list", base::ListValue());

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "list|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotConvertEmptyListValueTypeToString) {
  // Act & Assert
  EXPECT_FALSE(MaybeToString(base::Value(base::ListValue())));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetEmptyTimePeriodStorageListVirtualPrefValue) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set(
        "[virtual]:foo", base::DictValue().Set("bar", base::ListValue()));
  });

  // Act & Assert
  EXPECT_EQ(base::Value(0.0),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "[virtual]:foo|bar|time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotConvertBinaryValueTypeToString) {
  // Act & Assert
  EXPECT_FALSE(MaybeToString(base::Value(
      base::span<const uint8_t>({0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x2C, 0x20, 0x57,
                                 0x6F, 0x72, 0x6C, 0x64, 0x21}))));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetVirtualPrefValue) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set("[virtual]:foo", 1);
  });

  // Act & Assert
  EXPECT_EQ(base::Value(1), MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                                              "[virtual]:foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetUnknownVirtualPrefValue) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set("[virtual]:bar", 1);
  });

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "[virtual]:foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetBooleanProfilePrefValue) {
  // Arrange
  test::RegisterProfileBooleanPref("boolean", true);

  // Act & Assert
  EXPECT_EQ(base::Value(true),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "boolean"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetIntegerProfilePrefValue) {
  // Arrange
  test::RegisterProfileIntegerPref("integer", 123);

  // Act & Assert
  EXPECT_EQ(base::Value(123),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "integer"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDoubleProfilePrefValue) {
  // Arrange
  test::RegisterProfileDoublePref("double", 1.23);

  // Act & Assert
  EXPECT_EQ(base::Value(1.23),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "double"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetStringProfilePrefValue) {
  // Arrange
  test::RegisterProfileStringPref("string", "foo");

  // Act & Assert
  EXPECT_EQ(base::Value("foo"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "string"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetDictProfilePrefValue) {
  // Arrange
  test::RegisterProfileDictPref("dict", base::DictValue().Set("foo", "bar"));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedDictProfilePrefValue) {
  // Arrange
  test::RegisterProfileDictPref(
      "dict",
      base::DictValue().Set("foo", base::DictValue().Set("bar", "qux")));

  // Act & Assert
  EXPECT_EQ(
      base::Value("qux"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo|bar"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDeeplyNestedDictProfilePrefValue) {
  // Arrange
  test::RegisterProfileDictPref(
      "dict",
      base::DictValue().Set("foo", base::ListValue().Append("bar").Append(
                                       base::DictValue().Set("baz", "qux"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("qux"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo|1|baz"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedDictProfilePrefValueWithDotSeparatedPathComponents) {
  // Arrange
  test::RegisterProfileDictPref(
      "dict", base::DictValue().Set("foo.bar",
                                    base::DictValue().Set("baz.qux", "quux")));

  // Act & Assert
  EXPECT_EQ(base::Value("quux"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "dict|foo.bar|baz.qux"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetMalformedDictProfilePrefValue) {
  // Arrange
  test::RegisterProfileDictPref("dict",
                                base::DictValue().Set("foo.bar", "baz"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo.bar|baz"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), ""));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetListProfilePrefValue) {
  // Arrange
  test::RegisterProfileListPref("list",
                                base::ListValue().Append("foo").Append("bar"));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedListProfilePrefValue) {
  // Arrange
  test::RegisterProfileListPref(
      "list",
      base::ListValue().Append(base::ListValue().Append("foo").Append("bar")));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDeeplyNestedListProfilePrefValue) {
  // Arrange
  test::RegisterProfileListPref(
      "list", base::ListValue().Append(base::DictValue().Set(
                  "foo", base::ListValue().Append("bar").Append("baz"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("baz"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedListProfilePrefValueWithDotSeparatedPathComponents) {
  // Arrange
  test::RegisterProfileListPref(
      "list", base::ListValue().Append(base::DictValue().Set(
                  "foo.bar",
                  base::ListValue().Append("baz.qux").Append("quux.corge"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("quux.corge"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo.bar|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetListProfilePrefValueWithOutOfBoundsListIndicies) {
  // Arrange
  test::RegisterProfileListPref("list",
                                base::ListValue().Append("foo").Append("bar"));

  // Act & Assert
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|-1"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|2"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetMalformedListProfilePrefValue) {
  // Arrange
  test::RegisterProfileListPref("list", base::ListValue().Append("foo"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|bar"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), ""));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetBooleanLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateBooleanPref("boolean", true);

  // Act & Assert
  EXPECT_EQ(base::Value(true),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "boolean"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetIntegerLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateIntegerPref("integer", 123);

  // Act & Assert
  EXPECT_EQ(base::Value(123),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "integer"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDoubleLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateDoublePref("double", 1.23);

  // Act & Assert
  EXPECT_EQ(base::Value(1.23),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "double"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetStringLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateStringPref("string", "foo");

  // Act & Assert
  EXPECT_EQ(base::Value("foo"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "string"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDictLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateDictPref("dict",
                                   base::DictValue().Set("foo.bar", "baz"));

  // Act & Assert
  EXPECT_EQ(
      base::Value("baz"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo.bar"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedDictLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateDictPref(
      "dict",
      base::DictValue().Set("foo", base::DictValue().Set("bar", "qux")));

  // Act & Assert
  EXPECT_EQ(
      base::Value("qux"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo|bar"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDeeplyNestedDictLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateDictPref(
      "dict",
      base::DictValue().Set("foo", base::ListValue().Append("bar").Append(
                                       base::DictValue().Set("baz", "qux"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("qux"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo|1|baz"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedDictLocalStatePrefValueWithDotSeparatedPathComponents) {
  // Arrange
  test::RegisterLocalStateDictPref(
      "dict", base::DictValue().Set("foo.bar",
                                    base::DictValue().Set("baz.qux", "quux")));

  // Act & Assert
  EXPECT_EQ(base::Value("quux"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(),
                              "dict|foo.bar|baz.qux"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetMalformedDictLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateDictPref("dict",
                                   base::DictValue().Set("foo.bar", "baz"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|foo.bar|baz"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "dict|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), ""));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetListLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list", base::ListValue().Append("foo").Append("bar"));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedListLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list",
      base::ListValue().Append(base::ListValue().Append("foo").Append("bar")));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"),
            MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetDeeplyNestedListLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list", base::ListValue().Append(base::DictValue().Set(
                  "foo", base::ListValue().Append("bar").Append("baz"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("baz"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetNestedListLocalStatePrefValueWithDotSeparatedPathComponents) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list", base::ListValue().Append(base::DictValue().Set(
                  "foo.bar",
                  base::ListValue().Append("baz.qux").Append("quux.corge"))));

  // Act & Assert
  EXPECT_EQ(
      base::Value("quux.corge"),
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo.bar|1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetMalformedListLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateListPref("list", base::ListValue().Append("foo"));

  // Act & Assert
  EXPECT_FALSE(
      MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|0|foo"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|bar"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "|"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), ""));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetListLocalStatePrefValueWithOutOfBoundsListIndicies) {
  // Arrange
  test::RegisterLocalStateListPref(
      "list", base::ListValue().Append("foo").Append("bar"));

  // Act & Assert
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|-1"));
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "list|2"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetRootVirtualPrefValue) {
  // Arrange
  ON_CALL(ads_client_mock_, GetVirtualPrefs).WillByDefault([]() {
    return base::DictValue().Set("[virtual]:foo", 1);
  });

  // Act & Assert
  EXPECT_EQ(
      base::Value(1),
      MaybeGetRootPrefValue(GetAdsClient().GetVirtualPrefs(), "[virtual]:foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetRootProfilePrefValue) {
  // Arrange
  test::RegisterProfileIntegerPref("integer", 123);

  // Act & Assert
  EXPECT_EQ(base::Value(123),
            MaybeGetRootPrefValue(GetAdsClient().GetVirtualPrefs(), "integer"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetRootLocalStatePrefValue) {
  // Arrange
  test::RegisterLocalStateIntegerPref("integer", 123);

  // Act & Assert
  EXPECT_EQ(base::Value(123),
            MaybeGetRootPrefValue(GetAdsClient().GetVirtualPrefs(), "integer"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetRootUnknownPrefValue) {
  // Act & Assert
  EXPECT_FALSE(
      MaybeGetRootPrefValue(GetAdsClient().GetVirtualPrefs(), "unknown"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetDictPrefValue) {
  // Arrange
  const base::DictValue dict = base::DictValue().Set("foo", "bar");

  // Act & Assert
  EXPECT_EQ(base::Value("bar"), MaybeGetDictPrefValue(dict, "foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetUnknownDictPrefValue) {
  // Arrange
  const base::DictValue dict = base::DictValue().Set("foo", "bar");

  // Act & Assert
  EXPECT_FALSE(MaybeGetDictPrefValue(dict, "baz"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetListPrefValueByIndex) {
  // Arrange
  const base::ListValue list = base::ListValue().Append("foo").Append("bar");

  // Act & Assert
  EXPECT_EQ(base::Value("bar"), MaybeGetListPrefValue(list, "1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetListPrefValueWithOutOfBoundsIndex) {
  // Arrange
  const base::ListValue list = base::ListValue().Append("foo");

  // Act & Assert
  EXPECT_FALSE(MaybeGetListPrefValue(list, "1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetListPrefValueWithNonIntegerKey) {
  // Arrange
  const base::ListValue list = base::ListValue().Append("foo");

  // Act & Assert
  EXPECT_FALSE(MaybeGetListPrefValue(list, "bar"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       GetListPrefValueWithTimePeriodStorageSum) {
  // Arrange
  const base::ListValue list =
      base::ListValue()
          .Append(base::DictValue()
                      .Set("day", test::Now().InSecondsFSinceUnixEpoch())
                      .Set("value", 3.0))
          .Append(
              base::DictValue()
                  .Set("day", test::DistantPast().InSecondsFSinceUnixEpoch())
                  .Set("value", 7.0));

  // Act & Assert
  EXPECT_EQ(base::Value(3.0),
            MaybeGetListPrefValue(list, "time_period_storage=7d"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetListPrefValueWithInvalidTimePeriodStorageDuration) {
  // Arrange
  const base::ListValue list = base::ListValue().Append(
      base::DictValue()
          .Set("day", test::Now().InSecondsFSinceUnixEpoch())
          .Set("value", 3.0));

  // Act & Assert
  EXPECT_FALSE(MaybeGetListPrefValue(list, "time_period_storage=invalid"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetNextDictPrefValue) {
  // Arrange
  const base::Value pref_value(base::DictValue().Set("foo", "bar"));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"), MaybeGetNextPrefValue(pref_value, "foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, GetNextListPrefValue) {
  // Arrange
  const base::Value pref_value(base::ListValue().Append("foo").Append("bar"));

  // Act & Assert
  EXPECT_EQ(base::Value("bar"), MaybeGetNextPrefValue(pref_value, "1"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest,
       DoNotGetNextScalarPrefValue) {
  // Arrange
  const base::Value pref_value("scalar");

  // Act & Assert
  EXPECT_FALSE(MaybeGetNextPrefValue(pref_value, "foo"));
}

TEST_F(CruxAdsConditionMatcherPrefUtilInternalTest, DoNotGetUnknownPrefValue) {
  // Act & Assert
  EXPECT_FALSE(MaybeGetPrefValue(GetAdsClient().GetVirtualPrefs(), "foo.bar"));
}

}  // namespace crux_ads

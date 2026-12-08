// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.
#include "crux/browser/autofill/personal_details.h"

#include "components/os_crypt/async/browser/test_utils.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "crux/components/constants/pref_names.h"
#include "testing/gtest/include/gtest/gtest.h"

class PersonalDetailsTest : public testing::Test {
 protected:
  void SetUp() override {
    prefs_.registry()->RegisterStringPref(kLocalAutofillDetails, "");
  }
  TestingPrefServiceSimple prefs_;
};

TEST_F(PersonalDetailsTest, EncryptsAllFieldsAndRoundTrips) {
  auto key = os_crypt_async::GetTestEncryptorForTesting();
  base::DictValue data;
  data.Set("name", "Example Person");
  data.Set("dob", "2000-02-29");
  data.Set("address1", "123 Test Street");
  data.Set("phones", "+15555550101; +15555550102");
  data.Set("emails", "first@example.test; second@example.test");
  ASSERT_TRUE(crux::SavePersonalDetails(prefs_, *key, data));
  const auto& saved = prefs_.GetString(kLocalAutofillDetails);
  for (const auto [field, value] : data) {
    EXPECT_EQ(saved.find(value.GetString()), std::string::npos);
  }
  auto loaded = crux::LoadPersonalDetails(prefs_, *key);
  ASSERT_TRUE(loaded);
  EXPECT_EQ(*loaded, data);
}

TEST_F(PersonalDetailsTest, MissingKeyNeverWritesPlaintextOrOverwritesData) {
  auto key = os_crypt_async::GetTestEncryptorForTesting();
  base::DictValue data;
  data.Set("name", "Original name");
  ASSERT_TRUE(crux::SavePersonalDetails(prefs_, *key, data));
  const auto original = prefs_.GetString(kLocalAutofillDetails);
  auto missing = os_crypt_async::GetTestEncryptorWithoutKeysForTesting();
  EXPECT_FALSE(crux::LoadPersonalDetails(prefs_, *missing));
  data.Set("name", "Replacement name");
  EXPECT_FALSE(crux::SavePersonalDetails(prefs_, *missing, data));
  EXPECT_EQ(prefs_.GetString(kLocalAutofillDetails), original);
}

TEST_F(PersonalDetailsTest, WrongKeyAndCorruptionFailClosed) {
  auto key = os_crypt_async::GetTestEncryptorForTesting();
  base::DictValue data;
  data.Set("name", "Test name");
  ASSERT_TRUE(crux::SavePersonalDetails(prefs_, *key, data));
  auto other = os_crypt_async::GetTestEncryptorForTesting();
  EXPECT_FALSE(crux::LoadPersonalDetails(prefs_, *other));
  prefs_.SetString(kLocalAutofillDetails, "corrupted!");
  EXPECT_FALSE(crux::LoadPersonalDetails(prefs_, *key));
}

TEST_F(PersonalDetailsTest, RejectsInvalidDatesWithoutOverwriting) {
  auto key = os_crypt_async::GetTestEncryptorForTesting();
  base::DictValue data;
  data.Set("dob", "2001-02-29");
  EXPECT_FALSE(crux::SavePersonalDetails(prefs_, *key, data));
  EXPECT_TRUE(prefs_.GetString(kLocalAutofillDetails).empty());
  data.Set("dob", "2000-02-29");
  EXPECT_TRUE(crux::SavePersonalDetails(prefs_, *key, data));
}

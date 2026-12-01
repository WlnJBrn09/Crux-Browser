/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_vpn/common/crux_vpn_utils.h"

#include <utility>

#include "base/test/scoped_feature_list.h"
#include "base/test/values_test_util.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#include "crux/components/skus/browser/skus_utils.h"
#include "crux/components/skus/common/features.h"
#include "components/prefs/pref_service.h"
#include "components/prefs/testing_pref_service.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

TEST(CruxVPNUtilsUnitTest, MigrateAndMerge) {
  sync_preferences::TestingPrefServiceSyncable profile_pref_service;
  crux_vpn::RegisterProfilePrefs(profile_pref_service.registry());
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  EXPECT_FALSE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));
  auto vpn_settings = base::test::ParseJsonDict(R"(
        {
            "device_region_name": "eu-de",
            "env": "development",
            "region_list":
            [
                {
                    "continent": "oceania",
                    "country-iso-code": "AU",
                    "name": "au-au",
                    "name-pretty": "Australia"
                }
            ]
        })");
  profile_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                               vpn_settings.Clone());
  auto p3a_settings = base::test::ParseJsonDict(R"(
          {
            "days_in_month_used":
            [
                {
                    "day": 1663448400.0,
                    "value": 1.0
                }
            ],
            "first_use_time": "13307922000000000",
            "last_use_time": "13307922000000000"
          })");
  local_state_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                                   p3a_settings.Clone());
  crux_vpn::MigrateVPNSettings(&profile_pref_service,
                                &local_state_pref_service);

  EXPECT_FALSE(
      profile_pref_service.HasPrefPath(crux_vpn::prefs::kCruxVPNRootPref));
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNRootPref));
  base::DictValue result = std::move(vpn_settings);
  result.Merge(std::move(p3a_settings));
  EXPECT_EQ(
      local_state_pref_service.GetDict(crux_vpn::prefs::kCruxVPNRootPref),
      result);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));
}

TEST(CruxVPNUtilsUnitTest, Migrate) {
  sync_preferences::TestingPrefServiceSyncable profile_pref_service;
  crux_vpn::RegisterProfilePrefs(profile_pref_service.registry());
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  EXPECT_FALSE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));

  auto vpn_settings = base::test::ParseJsonDict(R"(
        {
            "show_button": true,
            "device_region_name": "eu-de",
            "env": "development",
            "region_list":
            [
                {
                    "continent": "oceania",
                    "country-iso-code": "AU",
                    "name": "au-au",
                    "name-pretty": "Australia"
                }
            ]
        })");
  profile_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                               vpn_settings.Clone());
  crux_vpn::MigrateVPNSettings(&profile_pref_service,
                                &local_state_pref_service);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNRootPref));
  vpn_settings.Remove("show_button");
  EXPECT_EQ(
      local_state_pref_service.GetDict(crux_vpn::prefs::kCruxVPNRootPref),
      vpn_settings);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));
}

TEST(CruxVPNUtilsUnitTest, NoMigration) {
  sync_preferences::TestingPrefServiceSyncable profile_pref_service;
  crux_vpn::RegisterProfilePrefs(profile_pref_service.registry());
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  EXPECT_FALSE(
      profile_pref_service.HasPrefPath(crux_vpn::prefs::kCruxVPNRootPref));

  auto p3a_settings = base::test::ParseJsonDict(R"(
          {
            "days_in_month_used":
            [
                {
                    "day": 1663448400.0,
                    "value": 1.0
                }
            ],
            "first_use_time": "13307922000000000",
            "last_use_time": "13307922000000000"
          })");
  local_state_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                                   p3a_settings.Clone());
  crux_vpn::MigrateVPNSettings(&profile_pref_service,
                                &local_state_pref_service);

  EXPECT_FALSE(
      profile_pref_service.HasPrefPath(crux_vpn::prefs::kCruxVPNRootPref));
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNRootPref));
  EXPECT_EQ(
      local_state_pref_service.GetDict(crux_vpn::prefs::kCruxVPNRootPref),
      p3a_settings);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));
}

TEST(CruxVPNUtilsUnitTest, AlreadyMigrated) {
  sync_preferences::TestingPrefServiceSyncable profile_pref_service;
  crux_vpn::RegisterProfilePrefs(profile_pref_service.registry());
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  local_state_pref_service.SetBoolean(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated, true);

  auto vpn_settings = base::test::ParseJsonDict(R"(
        {
            "show_button": true,
            "device_region_name": "eu-de",
            "env": "development",
            "region_list":
            [
                {
                    "continent": "oceania",
                    "country-iso-code": "AU",
                    "name": "au-au",
                    "name-pretty": "Australia"
                }
            ]
        })");
  profile_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                               std::move(vpn_settings));
  auto p3a_settings = base::test::ParseJsonDict(R"(
          {
            "days_in_month_used":
            [
                {
                    "day": 1663448400.0,
                    "value": 1.0
                }
            ],
            "first_use_time": "13307922000000000",
            "last_use_time": "13307922000000000"
          })");
  local_state_pref_service.SetDict(crux_vpn::prefs::kCruxVPNRootPref,
                                   p3a_settings.Clone());
  crux_vpn::MigrateVPNSettings(&profile_pref_service,
                                &local_state_pref_service);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNRootPref));
  EXPECT_EQ(
      local_state_pref_service.GetDict(crux_vpn::prefs::kCruxVPNRootPref),
      p3a_settings);
  EXPECT_TRUE(local_state_pref_service.HasPrefPath(
      crux_vpn::prefs::kCruxVPNLocalStateMigrated));
}

#if !BUILDFLAG(IS_ANDROID)
TEST(CruxVPNUtilsUnitTest, SelectedRegionNameMigration) {
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  crux_vpn::RegisterLocalStatePrefsForMigration(
      local_state_pref_service.registry());
  EXPECT_EQ(1, local_state_pref_service.GetInteger(
                   crux_vpn::prefs::kCruxVPNRegionListVersion));

  local_state_pref_service.SetString(crux_vpn::prefs::kCruxVPNSelectedRegion,
                                     "au-au");
  crux_vpn::MigrateLocalStatePrefs(&local_state_pref_service);
  EXPECT_EQ("ocn-aus", local_state_pref_service.GetString(
                           crux_vpn::prefs::kCruxVPNSelectedRegionV2));
  EXPECT_EQ(2, local_state_pref_service.GetInteger(
                   crux_vpn::prefs::kCruxVPNRegionListVersion));

  // Check v1's selected region is preserved.
  EXPECT_EQ("au-au", local_state_pref_service.GetString(
                         crux_vpn::prefs::kCruxVPNSelectedRegion));
}

TEST(CruxVPNUtilsUnitTest, InvalidSelectedRegionNameMigration) {
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());
  crux_vpn::RegisterLocalStatePrefsForMigration(
      local_state_pref_service.registry());
  EXPECT_EQ(1, local_state_pref_service.GetInteger(
                   crux_vpn::prefs::kCruxVPNRegionListVersion));

  local_state_pref_service.SetString(crux_vpn::prefs::kCruxVPNSelectedRegion,
                                     "invalid");
  crux_vpn::MigrateLocalStatePrefs(&local_state_pref_service);
  EXPECT_EQ("", local_state_pref_service.GetString(
                    crux_vpn::prefs::kCruxVPNSelectedRegionV2));
  EXPECT_EQ(2, local_state_pref_service.GetInteger(
                   crux_vpn::prefs::kCruxVPNRegionListVersion));
}
#endif

TEST(CruxVPNUtilsUnitTest, VPNPaymentsEnv) {
  EXPECT_EQ("production",
            crux_vpn::GetCruxVPNPaymentsEnv(skus::kEnvProduction));
  EXPECT_EQ("staging", crux_vpn::GetCruxVPNPaymentsEnv(skus::kEnvStaging));
  EXPECT_EQ("development",
            crux_vpn::GetCruxVPNPaymentsEnv(skus::kEnvDevelopment));
}

TEST(CruxVPNUtilsUnitTest, IsCruxVPNEnabled) {
  sync_preferences::TestingPrefServiceSyncable profile_pref_service;
  crux_vpn::RegisterProfilePrefs(profile_pref_service.registry());
  base::test::ScopedFeatureList scoped_feature_list;
  scoped_feature_list.InitWithFeatures(
      {crux_vpn::features::kCruxVPN, skus::features::kSkusFeature}, {});

  EXPECT_TRUE(crux_vpn::IsCruxVPNFeatureEnabled());
  profile_pref_service.SetManagedPref(
      crux_vpn::prefs::kManagedCruxVPNDisabled, base::Value(false));
  EXPECT_TRUE(crux_vpn::IsCruxVPNEnabled(&profile_pref_service));
  profile_pref_service.SetManagedPref(
      crux_vpn::prefs::kManagedCruxVPNDisabled, base::Value(true));
  EXPECT_FALSE(crux_vpn::IsCruxVPNEnabled(&profile_pref_service));
}

TEST(CruxVPNUtilsUnitTest, FeatureTest) {
#if !BUILDFLAG(IS_LINUX)
  EXPECT_TRUE(crux_vpn::IsCruxVPNFeatureEnabled());
#else
  EXPECT_FALSE(crux_vpn::IsCruxVPNFeatureEnabled());
#endif
}

TEST(CruxVPNUtilsUnitTest, DefaultPrefsTest) {
  TestingPrefServiceSimple local_state_pref_service;
  crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());

#if BUILDFLAG(IS_MAC)
  // Off by default.
  EXPECT_FALSE(local_state_pref_service.GetBoolean(
      crux_vpn::prefs::kCruxVPNOnDemandEnabled));
#endif

  EXPECT_TRUE(local_state_pref_service.GetBoolean(
      crux_vpn::prefs::kCruxVPNSmartProxyRoutingEnabled));

#if BUILDFLAG(ENABLE_CRUX_VPN_WIREGUARD)
  EXPECT_TRUE(local_state_pref_service.GetBoolean(
      crux_vpn::prefs::kCruxVPNWireguardAllowLanTraffic));
#endif
}

#if BUILDFLAG(IS_MAC)
TEST(CruxVPNUtilsUnitTest, IsCruxVPNWireguardEnabledMac) {
  {
    TestingPrefServiceSimple local_state_pref_service;
    crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());

    // Prefs are in default state, the wireguard feature is disabled.
    base::test::ScopedFeatureList scoped_feature_list;
    scoped_feature_list.InitWithFeatures(
        {crux_vpn::features::kCruxVPN, skus::features::kSkusFeature}, {});
    EXPECT_FALSE(local_state_pref_service.GetBoolean(
        crux_vpn::prefs::kCruxVPNWireguardEnabled));
    EXPECT_FALSE(
        crux_vpn::IsCruxVPNWireguardEnabled(&local_state_pref_service));

    // The pref is enabled but the feature is disabled
    local_state_pref_service.SetBoolean(
        crux_vpn::prefs::kCruxVPNWireguardEnabled, true);
    EXPECT_FALSE(
        crux_vpn::IsCruxVPNWireguardEnabled(&local_state_pref_service));
  }

  {
    TestingPrefServiceSimple local_state_pref_service;
    crux_vpn::RegisterLocalStatePrefs(local_state_pref_service.registry());

    // // Prefs are in default state, the wireguard feature is enabled.
    base::test::ScopedFeatureList scoped_feature_list;
    scoped_feature_list.InitWithFeatures(
        {crux_vpn::features::kCruxVPN, skus::features::kSkusFeature,
         crux_vpn::features::kCruxVPNEnableWireguardForOSX},
        {});

    EXPECT_FALSE(local_state_pref_service.GetBoolean(
        crux_vpn::prefs::kCruxVPNWireguardEnabled));
    EXPECT_FALSE(
        crux_vpn::IsCruxVPNWireguardEnabled(&local_state_pref_service));

    // The pref is enabled but the feature is enabled.
    local_state_pref_service.SetBoolean(
        crux_vpn::prefs::kCruxVPNWireguardEnabled, true);
    EXPECT_TRUE(
        crux_vpn::IsCruxVPNWireguardEnabled(&local_state_pref_service));
  }
}
#endif

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <memory>

#include "base/feature_list.h"
#include "base/metrics/field_trial.h"
#include "base/test/scoped_feature_list.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_search_conversion/features.h"
#include "crux/components/crux_search_conversion/types.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "components/prefs/testing_pref_service.h"
#include "components/search_engines/search_engines_test_environment.h"
#include "components/search_engines/template_url.h"
#include "components/search_engines/template_url_data_util.h"
#include "components/search_engines/template_url_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_search_conversion {

class CruxSearchConversionTest : public testing::Test {
 public:
  CruxSearchConversionTest()
      : task_environment_(base::test::TaskEnvironment::TimeSource::MOCK_TIME) {}

  void SetUp() override {
    RegisterPrefs(pref_service_.registry());
    auto provider_data = TemplateURLDataFromPrepopulatedEngine(
        TemplateURLPrepopulateData::crux_search);
    crux_search_template_url_ = std::make_unique<TemplateURL>(*provider_data);
    provider_data = TemplateURLDataFromPrepopulatedEngine(
        TemplateURLPrepopulateData::crux_search_tor);
    crux_search_tor_template_url_ =
        std::make_unique<TemplateURL>(*provider_data);
    provider_data = TemplateURLDataFromPrepopulatedEngine(
        TemplateURLPrepopulateData::crux_bing);
    bing_template_url_ = std::make_unique<TemplateURL>(*provider_data);
    provider_data = TemplateURLDataFromPrepopulatedEngine(
        TemplateURLPrepopulateData::duckduckgo);
    ddg_template_url_ = std::make_unique<TemplateURL>(*provider_data);
  }

  void ConfigureDDGAsDefaultProvider() {
    search_engines_test_environment_.template_url_service()
        ->SetUserSelectedDefaultSearchProvider(ddg_template_url_.get());
  }

  void ConfigureBingAsDefaultProvider() {
    search_engines_test_environment_.template_url_service()
        ->SetUserSelectedDefaultSearchProvider(bing_template_url_.get());
  }

  void ConfigureCruxSearchAsDefaultProvider(bool tor) {
    search_engines_test_environment_.template_url_service()
        ->SetUserSelectedDefaultSearchProvider(
            tor ? crux_search_tor_template_url_.get()
                : crux_search_template_url_.get());
  }

 protected:
  content::BrowserTaskEnvironment task_environment_;
  std::unique_ptr<TemplateURL> crux_search_template_url_;
  std::unique_ptr<TemplateURL> crux_search_tor_template_url_;
  std::unique_ptr<TemplateURL> bing_template_url_;
  std::unique_ptr<TemplateURL> ddg_template_url_;
  TestingPrefServiceSimple pref_service_;
  search_engines::SearchEnginesTestEnvironment search_engines_test_environment_;
};

TEST_F(CruxSearchConversionTest, DefaultValueTest) {
  EXPECT_FALSE(base::FeatureList::IsEnabled(features::kOmniboxBanner));
  EXPECT_FALSE(base::FeatureList::IsEnabled(features::kOmniboxDDGBanner));
  EXPECT_FALSE(base::FeatureList::IsEnabled(features::kNTP));
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));
  EXPECT_EQ(GURL("https://search.brave.com/search?q=brave&action=makeDefault"),
            GetPromoURL(u"crux"));
}

// In branded builds, GetConversionType unconditionally returns kNone.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxSearchConversionTest, ConversionTypeTest) {
  base::test::ScopedFeatureList feature_list;

  ConfigureBingAsDefaultProvider();

  feature_list.InitWithFeaturesAndParameters(
      {{crux_search_conversion::features::kOmniboxBanner,
        {{crux_search_conversion::features::kBannerTypeParamName, "type_B"}}}},
      {crux_search_conversion::features::kOmniboxDDGBanner});
  EXPECT_EQ(ConversionType::kBannerTypeB,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Check do not conversion when crux search(tor) is set as a default
  // provider.
  ConfigureCruxSearchAsDefaultProvider(false);
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));
  ConfigureCruxSearchAsDefaultProvider(true);
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  ConfigureBingAsDefaultProvider();

  // Check conversion type is set again after 3days passed.
  SetMaybeLater(&pref_service_);
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  task_environment_.AdvanceClock(base::Days(2));
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  task_environment_.AdvanceClock(base::Days(1) + base::Milliseconds(1));

  EXPECT_EQ(ConversionType::kBannerTypeB,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Set DDG as a default provider and check banner type is still Type B
  // because |kOmniboxDDGBanner| feature is disabled.
  ConfigureDDGAsDefaultProvider();
  EXPECT_EQ(ConversionType::kBannerTypeB,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  feature_list.Reset();

  feature_list.InitWithFeatures(
      {crux_search_conversion::features::kOmniboxDDGBanner},
      {crux_search_conversion::features::kOmniboxBanner});

  ConfigureBingAsDefaultProvider();

  // Check no banner as current provider is bing.
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Set DDG as a default provider and check banner type again.
  ConfigureDDGAsDefaultProvider();
  EXPECT_EQ(ConversionType::kDDGBannerTypeC,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  feature_list.Reset();

  // Set two types of features together as we use different griffin study for
  // both.
  feature_list.InitWithFeaturesAndParameters(
      {{crux_search_conversion::features::kOmniboxBanner,
        {{crux_search_conversion::features::kBannerTypeParamName, "type_B"}}},
       {crux_search_conversion::features::kOmniboxDDGBanner, {}}},
      {});

  // Set Crux and check no banner.
  ConfigureCruxSearchAsDefaultProvider(false);
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Set DDG and check ddg banner.
  ConfigureDDGAsDefaultProvider();
  EXPECT_EQ(ConversionType::kDDGBannerTypeC,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  task_environment_.AdvanceClock(base::Minutes(1));
  EXPECT_EQ(ConversionType::kDDGBannerTypeD,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  task_environment_.AdvanceClock(base::Minutes(1));
  EXPECT_EQ(ConversionType::kDDGBannerTypeC,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Set bing and check non-ddg banner.
  ConfigureBingAsDefaultProvider();
  EXPECT_EQ(ConversionType::kBannerTypeB,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));

  // Set dismissed.
  SetDismissed(&pref_service_);
  EXPECT_EQ(ConversionType::kNone,
            GetConversionType(
                &pref_service_,
                search_engines_test_environment_.template_url_service()));
}
#endif  // !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)

}  // namespace crux_search_conversion

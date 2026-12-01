// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/components/crux_search/browser/crux_search_default_host.h"

#include <memory>
#include <string>

#include "base/feature_list.h"
#include "base/metrics/field_trial.h"
#include "base/strings/utf_string_conversions.h"
#include "base/test/mock_callback.h"
#include "base/test/scoped_feature_list.h"
#include "base/test/task_environment.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/crux_search/browser/prefs.h"
#include "crux/components/crux_search/common/features.h"
#include "crux/components/crux_search_conversion/features.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "crux/components/l10n/common/test/scoped_default_locale.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/testing_pref_service.h"
#include "components/search_engines/search_engines_test_environment.h"
#include "components/search_engines/template_url.h"
#include "components/search_engines/template_url_data.h"
#include "components/search_engines/template_url_service.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_search {
namespace {

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

std::unique_ptr<TemplateURL> CreateSearchProvider(std::string host) {
  std::string base_url = "https://" + host + '/';
  TemplateURLData data;
  data.SetShortName(base::UTF8ToUTF16(base_url));
  data.SetKeyword(base::UTF8ToUTF16(base_url));
  data.SetURL(base_url + "url?bar={searchTerms}");
  data.new_tab_url = base_url + "newtab";
  data.alternate_urls.push_back(base_url + "alt#quux={searchTerms}");
  return std::make_unique<TemplateURL>(data);
}

class CruxSearchDefaultHostTest : public ::testing::Test {
 protected:
  using MockGetCanSetCallback = base::MockCallback<
      CruxSearchDefaultHost::GetCanSetDefaultSearchProviderCallback>;

  CruxSearchDefaultHostTest() {
    feature_list_.InitAndEnableFeatureWithParameters(
        crux_search::features::kCruxSearchDefaultAPIFeature,
        {{crux_search::features::kCruxSearchDefaultAPIDailyLimitName, "3"},
         {crux_search::features::kCruxSearchDefaultAPITotalLimitName, "10"}});
  }

  ~CruxSearchDefaultHostTest() override = default;

  void SetUp() override {
    pref_service_.registry()->RegisterListPref(prefs::kDailyAsked);
    pref_service_.registry()->RegisterIntegerPref(prefs::kTotalAsked, 0);
    crux_search_conversion::RegisterPrefs(pref_service_.registry());
  }

  void TearDown() override {
    pref_service_.ClearPref(prefs::kDailyAsked);
    pref_service_.ClearPref(prefs::kTotalAsked);
  }

  std::unique_ptr<CruxSearchDefaultHost> GetAPIHost(const std::string& host) {
    return std::make_unique<CruxSearchDefaultHost>(
        host, search_engines_test_environment_.template_url_service(),
        &pref_service_);
  }

  TemplateURL* AddSearchProviderForHost(const std::string& host) {
    return search_engines_test_environment_.template_url_service()->Add(
        CreateSearchProvider(host));
  }

  base::test::SingleThreadTaskEnvironment task_environment_;
  TestingPrefServiceSimple pref_service_;
  search_engines::SearchEnginesTestEnvironment search_engines_test_environment_;
  base::test::ScopedFeatureList feature_list_;
};

TEST_F(CruxSearchDefaultHostTest, AllowsIfPresent) {
  auto host = GetAPIHost("search.test.com");
  // Add a search provider
  AddSearchProviderForHost("search.test.com");
  // Verify can ask to set default
  MockGetCanSetCallback first;
  EXPECT_CALL(first, Run(true));
  host->GetCanSetDefaultSearchProvider(first.Get());
}

TEST_F(CruxSearchDefaultHostTest, DisallowsIfNotPresent) {
  auto host = GetAPIHost("search.test.com");
  // Do not add search provider
  // Verify can not ask to set default
  MockGetCanSetCallback first;
  EXPECT_CALL(first, Run(false));
  host->GetCanSetDefaultSearchProvider(first.Get());
}

TEST_F(CruxSearchDefaultHostTest, DisallowsIfDefault) {
  auto host = GetAPIHost("search.test.com");
  // Add a search provider for the host
  auto* provider = AddSearchProviderForHost("search.test.com");
  ASSERT_TRUE(
      search_engines_test_environment_.template_url_service()->CanMakeDefault(
          provider));
  search_engines_test_environment_.template_url_service()
      ->SetUserSelectedDefaultSearchProvider(provider);
  // Verify can not ask to set default
  MockGetCanSetCallback first;
  EXPECT_CALL(first, Run(false));
  host->GetCanSetDefaultSearchProvider(first.Get());
}

TEST_F(CruxSearchDefaultHostTest, AllowsIfNotDefault) {
  auto host = GetAPIHost("search.test.com");
  // Add a search provider for the host
  AddSearchProviderForHost("search.test.com");
  // Make another search provider default
  auto* default_provider = AddSearchProviderForHost("search.test2.com");
  ASSERT_TRUE(
      search_engines_test_environment_.template_url_service()->CanMakeDefault(
          default_provider));
  search_engines_test_environment_.template_url_service()
      ->SetUserSelectedDefaultSearchProvider(default_provider);
  // Verify can set default since current host is not default
  MockGetCanSetCallback first;
  EXPECT_CALL(first, Run(true));
  host->GetCanSetDefaultSearchProvider(first.Get());
}

TEST_F(CruxSearchDefaultHostTest, DisallowsAfterMaxTimesAsked) {
  auto host = GetAPIHost("search.test.com");
  // Add a search provider for the host
  AddSearchProviderForHost("search.test.com");
  // Verify can initially set default
  MockGetCanSetCallback first, second, third, fourth;
  EXPECT_CALL(first, Run(true));
  EXPECT_CALL(second, Run(true));
  EXPECT_CALL(third, Run(true));
  EXPECT_CALL(fourth, Run(false));
  // Callback is called synchronously, so we don't need to wait.
  host->GetCanSetDefaultSearchProvider(first.Get());
  host->GetCanSetDefaultSearchProvider(second.Get());
  host->GetCanSetDefaultSearchProvider(third.Get());
  host->GetCanSetDefaultSearchProvider(fourth.Get());
}

// Crux Search conversion promotions are suppressed in branded builds.
#if !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
TEST_F(CruxSearchDefaultHostTest, CanSetDefaultAlwaysTestWithSearchPromotion) {
  base::test::ScopedFeatureList feature_list;

  crux_l10n::test::ScopedDefaultLocale scoped_default_locale{"en_US"};

  auto host = GetAPIHost("search.test.com");
  // Add a search provider for the host
  AddSearchProviderForHost("search.test.com");
  // Make another search provider default
  auto* default_provider = AddSearchProviderForHost("search.test2.com");
  ASSERT_TRUE(
      search_engines_test_environment_.template_url_service()->CanMakeDefault(
          default_provider));
  search_engines_test_environment_.template_url_service()
      ->SetUserSelectedDefaultSearchProvider(default_provider);

  // Failed at fourth try by default.
  MockGetCanSetCallback first, second, third, fourth, fifth, sixth, seventh;
  EXPECT_CALL(first, Run(true));
  EXPECT_CALL(second, Run(true));
  EXPECT_CALL(third, Run(true));
  EXPECT_CALL(fourth, Run(false));

  host->GetCanSetDefaultSearchProvider(first.Get());
  host->GetCanSetDefaultSearchProvider(second.Get());
  host->GetCanSetDefaultSearchProvider(third.Get());
  host->GetCanSetDefaultSearchProvider(fourth.Get());

  feature_list.InitAndEnableFeatureWithParameters(
      crux_search_conversion::features::kOmniboxBanner,
      {{crux_search_conversion::features::kBannerTypeParamName, "type_C"}});
  host->SetCanAlwaysSetDefault();

  // Can set after calling SetCanAlwaysSetDefault() with omnibox banner
  // promotion features enabled.
  EXPECT_CALL(fifth, Run(true));
  host->GetCanSetDefaultSearchProvider(fifth.Get());

  feature_list.Reset();
  host->SetCanAlwaysSetDefault();

  // Can't set if promotion feature is disabled.
  EXPECT_CALL(sixth, Run(false));
  host->GetCanSetDefaultSearchProvider(sixth.Get());

  feature_list.Reset();
  feature_list.InitAndEnableFeature(crux_search_conversion::features::kNTP);
  host->SetCanAlwaysSetDefault();

  // Can set if ntp promotion feature is enabled.
  EXPECT_CALL(seventh, Run(true));
  host->GetCanSetDefaultSearchProvider(seventh.Get());
}
#endif  // !BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)

}  // namespace
}  // namespace crux_search

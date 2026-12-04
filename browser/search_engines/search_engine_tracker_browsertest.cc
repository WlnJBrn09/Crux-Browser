/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/search_engines/search_engine_tracker.h"

#include <memory>

#include "base/test/metrics/histogram_tester.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/constants/pref_names.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/web_discovery/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#include "chrome/browser/search_engines/template_url_service_factory.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "chrome/test/base/search_test_utils.h"
#include "components/country_codes/country_codes.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "components/regional_capabilities/regional_capabilities_prefs.h"
#include "components/regional_capabilities/regional_capabilities_service.h"
#include "components/search_engines/search_engines_pref_names.h"
#include "components/search_engines/template_url_prepopulate_data.h"
#include "content/public/test/browser_test.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

class SearchEngineProviderP3ATest : public InProcessBrowserTest {
 public:
  SearchEngineProviderP3ATest() {
    histogram_tester_ = std::make_unique<base::HistogramTester>();

    // Override the default region. Defaults vary and this
    // ties the expected test results to a specific region
    // so everyone sees the same behaviour.
    //
    // May also help with unstable test results in ci.
    create_services_subscription_ =
        BrowserContextDependencyManager::GetInstance()
            ->RegisterCreateServicesCallbackForTesting(
                base::BindRepeating(&OverrideCountryID, "US"));
  }

 private:
  static void OverrideCountryID(const std::string& country_id,
                                content::BrowserContext* context) {
    auto id = country_codes::CountryId(country_id);
    auto* pref_service = Profile::FromBrowserContext(context)->GetPrefs();
    pref_service->SetInteger(regional_capabilities::prefs::kCountryIDAtInstall,
                             id.Serialize());
    // These tests switch away from and back to the upstream engine, so pin
    // the data version whose US default is that engine. New profiles now
    // default to DuckDuckGo.
    pref_service->SetInteger(prefs::kCruxDefaultSearchVersion, 35);
  }

 protected:
  std::unique_ptr<base::HistogramTester> histogram_tester_;
  base::CallbackListSubscription create_services_subscription_;
};

IN_PROC_BROWSER_TEST_F(SearchEngineProviderP3ATest, DefaultSearchEngineP3A) {
  // Check that the metric is reported on startup.
  // By default, Rewards is disabled
  histogram_tester_->ExpectUniqueSample(kDefaultSearchEngineMetric,
                                        SearchEngineP3A::kCrux, 1);
  // Since Rewards is disabled, NonRewards metric should have the value
  histogram_tester_->ExpectUniqueSample(kNonRewardsDefaultEngineMetric,
                                        SearchEngineP3A::kCrux, 1);
  // And Rewards metric should be invalidated
  histogram_tester_->ExpectUniqueSample(kRewardsDefaultEngineMetric,
                                        INT_MAX - 1, 1);
  // Wallet connected metric should be invalidated (Crux Search + Rewards
  // disabled)
  histogram_tester_->ExpectUniqueSample(kNonCruxSearchWalletConnectedMetric,
                                        INT_MAX - 1, 1);

  auto* service =
      TemplateURLServiceFactory::GetForProfile(browser()->GetProfile());
  search_test_utils::WaitForTemplateURLServiceToLoad(service);

  auto regional_engines =
      regional_capabilities::RegionalCapabilitiesServiceFactory::GetForProfile(
          browser()->GetProfile())
          ->GetRegionalPrepopulatedEngines();

  // Check that changing the default engine triggers emitting of a new value.
  auto ddg_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO);
  TemplateURL ddg_url(*ddg_data);

  service->SetUserSelectedDefaultSearchProvider(&ddg_url);
  histogram_tester_->ExpectBucketCount(kDefaultSearchEngineMetric,
                                       SearchEngineP3A::kDuckDuckGo, 1);
  histogram_tester_->ExpectBucketCount(kNonRewardsDefaultEngineMetric,
                                       SearchEngineP3A::kDuckDuckGo, 1);
  histogram_tester_->ExpectUniqueSample(kRewardsDefaultEngineMetric,
                                        INT_MAX - 1, 2);
  // Still invalidated (non-Crux Search but Rewards disabled)
  histogram_tester_->ExpectUniqueSample(kNonCruxSearchWalletConnectedMetric,
                                        INT_MAX - 1, 2);

  // Enable Rewards and check metrics switch
  PrefService* prefs = browser()->GetProfile()->GetPrefs();
  prefs->SetBoolean(crux_rewards::prefs::kEnabled, true);

  // Now Rewards metric should have the value and NonRewards should be
  // invalidated
  histogram_tester_->ExpectBucketCount(kRewardsDefaultEngineMetric,
                                       SearchEngineP3A::kDuckDuckGo, 1);
  histogram_tester_->ExpectBucketCount(kNonRewardsDefaultEngineMetric,
                                       INT_MAX - 1, 1);
  // Wallet connected metric should now report 0 (non-Crux Search + Rewards
  // enabled + no wallet)
  histogram_tester_->ExpectBucketCount(kNonCruxSearchWalletConnectedMetric, 0,
                                       1);

  // Connect a wallet
  prefs->SetString(crux_rewards::prefs::kExternalWalletType, "uphold");
  // Wallet connected metric should now report 1 (wallet connected)
  histogram_tester_->ExpectBucketCount(kNonCruxSearchWalletConnectedMetric, 1,
                                       1);

  // Check switching back to original engine.
  auto crux_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX);
  TemplateURL crux_url(*crux_data);
  service->SetUserSelectedDefaultSearchProvider(&crux_url);
  histogram_tester_->ExpectBucketCount(kDefaultSearchEngineMetric,
                                       SearchEngineP3A::kCrux, 2);
  // With Rewards enabled, Rewards metric should show Crux
  histogram_tester_->ExpectBucketCount(kRewardsDefaultEngineMetric,
                                       SearchEngineP3A::kCrux, 1);
  histogram_tester_->ExpectBucketCount(kNonRewardsDefaultEngineMetric,
                                       INT_MAX - 1, 2);
  // Wallet connected metric should be invalidated again (Crux Search)
  histogram_tester_->ExpectBucketCount(kNonCruxSearchWalletConnectedMetric,
                                       INT_MAX - 1, 3);

  // Disable Rewards again
  prefs->SetBoolean(crux_rewards::prefs::kEnabled, false);
  // NonRewards metric should have the value again
  histogram_tester_->ExpectBucketCount(kNonRewardsDefaultEngineMetric,
                                       SearchEngineP3A::kCrux, 2);
  histogram_tester_->ExpectBucketCount(kRewardsDefaultEngineMetric, INT_MAX - 1,
                                       3);
  // Still invalidated (Crux Search + Rewards disabled)
  histogram_tester_->ExpectBucketCount(kNonCruxSearchWalletConnectedMetric,
                                       INT_MAX - 1, 4);

  // Check that incognito or TOR profiles do not emit the metric.
  CreateIncognitoBrowser();
#if BUILDFLAG(ENABLE_TOR)
  crux::NewOffTheRecordWindowTor(browser());
#endif

  histogram_tester_->ExpectTotalCount(kDefaultSearchEngineMetric, 5);
  histogram_tester_->ExpectTotalCount(kRewardsDefaultEngineMetric, 5);
  histogram_tester_->ExpectTotalCount(kNonRewardsDefaultEngineMetric, 5);
  histogram_tester_->ExpectTotalCount(kNonCruxSearchWalletConnectedMetric, 6);
}

IN_PROC_BROWSER_TEST_F(SearchEngineProviderP3ATest, SwitchSearchEngineP3A) {
  // Check that the metric is reported on startup.
  // Since we override the region to US, Crux Search should be the default
  auto start_count_crux = histogram_tester_->GetBucketCount(
      kSwitchSearchEngineMetric, SearchEngineSwitchP3A::kNoSwitchCrux);
  // We should see kNoSwitchCrux since Crux is default in US region
  EXPECT_GT(start_count_crux, 0);

  // Load service for switching the default search engine.
  auto* service =
      TemplateURLServiceFactory::GetForProfile(browser()->GetProfile());
  search_test_utils::WaitForTemplateURLServiceToLoad(service);

  auto regional_engines =
      regional_capabilities::RegionalCapabilitiesServiceFactory::GetForProfile(
          browser()->GetProfile())
          ->GetRegionalPrepopulatedEngines();
  // Check that changing the default engine triggers emission of a new value.
  auto ddg_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO);
  TemplateURL ddg_url(*ddg_data);

  service->SetUserSelectedDefaultSearchProvider(&ddg_url);
  // This assumes Crux Search is the default!
  histogram_tester_->ExpectBucketCount(kSwitchSearchEngineMetric,
                                       SearchEngineSwitchP3A::kCruxToDDG, 1);

  // Check additional changes.
  auto crux_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_CRUX);
  TemplateURL crux_url(*crux_data);

  service->SetUserSelectedDefaultSearchProvider(&crux_url);
  histogram_tester_->ExpectBucketCount(kSwitchSearchEngineMetric,
                                       SearchEngineSwitchP3A::kDDGToCrux, 1);

  // Check additional changes.
  auto bing_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_BING);
  TemplateURL bing_url(*bing_data);

  service->SetUserSelectedDefaultSearchProvider(&bing_url);
  histogram_tester_->ExpectBucketCount(kSwitchSearchEngineMetric,
                                       SearchEngineSwitchP3A::kCruxToOther, 1);

  // Check switching back to original engine.
  service->SetUserSelectedDefaultSearchProvider(&crux_url);
  histogram_tester_->ExpectBucketCount(kSwitchSearchEngineMetric,
                                       SearchEngineSwitchP3A::kOtherToCrux, 1);

  // Check that incognito or TOR profiles do not emit the metric.
  histogram_tester_->ExpectTotalCount(kSwitchSearchEngineMetric, 5);
  CreateIncognitoBrowser();
#if BUILDFLAG(ENABLE_TOR)
  crux::NewOffTheRecordWindowTor(browser());
#endif

  histogram_tester_->ExpectTotalCount(kSwitchSearchEngineMetric, 5);
}

#if BUILDFLAG(ENABLE_WEB_DISCOVERY)
IN_PROC_BROWSER_TEST_F(SearchEngineProviderP3ATest, WebDiscoveryEnabledP3A) {
  histogram_tester_->ExpectBucketCount(kWebDiscoveryEnabledMetric, 0, 1);
  histogram_tester_->ExpectUniqueSample(kWebDiscoveryDefaultEngineMetric,
                                        INT_MAX - 1, 1);

  PrefService* prefs = browser()->GetProfile()->GetPrefs();
  prefs->SetBoolean(kWebDiscoveryEnabled, true);

  histogram_tester_->ExpectBucketCount(kWebDiscoveryEnabledMetric, 1, 1);
  histogram_tester_->ExpectBucketCount(kWebDiscoveryDefaultEngineMetric,
                                       SearchEngineP3A::kCrux, 1);

  // Test changing search engine while web discovery is enabled
  auto* service =
      TemplateURLServiceFactory::GetForProfile(browser()->GetProfile());
  search_test_utils::WaitForTemplateURLServiceToLoad(service);

  auto regional_engines =
      regional_capabilities::RegionalCapabilitiesServiceFactory::GetForProfile(
          browser()->GetProfile())
          ->GetRegionalPrepopulatedEngines();

  auto ddg_data = TemplateURLPrepopulateData::GetPrepopulatedEngine(
      *browser()->GetProfile()->GetPrefs(), regional_engines,
      TemplateURLPrepopulateData::PREPOPULATED_ENGINE_ID_DUCKDUCKGO);
  TemplateURL ddg_url(*ddg_data);
  service->SetUserSelectedDefaultSearchProvider(&ddg_url);

  histogram_tester_->ExpectBucketCount(kWebDiscoveryDefaultEngineMetric,
                                       SearchEngineP3A::kDuckDuckGo, 1);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  histogram_tester_->ExpectUniqueSample(kWebDiscoveryAndAdsMetric, 0, 3);
  prefs->SetBoolean(crux_ads::prefs::kNotificationsEnabled, true);
  histogram_tester_->ExpectBucketCount(kWebDiscoveryAndAdsMetric, 1, 1);
  histogram_tester_->ExpectBucketCount(kWebDiscoveryDefaultEngineMetric,
                                       SearchEngineP3A::kDuckDuckGo, 2);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

  prefs->SetBoolean(kWebDiscoveryEnabled, false);
  histogram_tester_->ExpectBucketCount(kWebDiscoveryEnabledMetric, 0, 2);
  histogram_tester_->ExpectBucketCount(kWebDiscoveryDefaultEngineMetric,
                                       INT_MAX - 1, 2);

#if BUILDFLAG(ENABLE_CRUX_ADS)
  histogram_tester_->ExpectBucketCount(kWebDiscoveryAndAdsMetric, 0, 4);
  histogram_tester_->ExpectTotalCount(kWebDiscoveryAndAdsMetric, 5);
  histogram_tester_->ExpectTotalCount(kWebDiscoveryDefaultEngineMetric, 5);
#else
  histogram_tester_->ExpectTotalCount(kWebDiscoveryDefaultEngineMetric, 4);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
}
#endif

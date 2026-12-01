/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/scoped_observation.h"
#include "crux/browser/perf/crux_perf_switches.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_test.h"
#include "content/public/test/browser_test_utils.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/components/crux_ads/core/public/prefs/pref_names.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_service_factory.h"
#include "crux/components/crux_rewards/content/rewards_service.h"
#include "crux/components/crux_rewards/content/rewards_service_observer.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/speedreader/speedreader_service_factory.h"
#include "crux/components/speedreader/speedreader_service.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
namespace {
class TestRewardsServiceObserver
    : public crux_rewards::RewardsServiceObserver {
 public:
  void WaitForServiceInitialized(crux_rewards::RewardsService* service) {
    if (service->IsInitialized()) {
      return;
    }

    observer_.Observe(service);
    run_loop_.Run();
  }

 private:
  void OnRewardsInitialized(crux_rewards::RewardsService*) override {
    run_loop_.Quit();
  }

  base::RunLoop run_loop_;
  base::ScopedObservation<crux_rewards::RewardsService,
                          crux_rewards::RewardsServiceObserver>
      observer_{this};
};
}  // namespace
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

class CruxSpeedFeatureProcessorBrowserTest : public InProcessBrowserTest {
 protected:
  void SetUpCommandLine(base::CommandLine* command_line) override {
    InProcessBrowserTest::SetUpCommandLine(command_line);
    command_line->AppendSwitch(
        perf::switches::kEnableCruxFeaturesForPerfTesting);
  }

#if BUILDFLAG(ENABLE_SPEEDREADER)
  bool SpeedreaderIsEnabled() {
    auto* speedreader_service =
        speedreader::SpeedreaderServiceFactory::GetForBrowserContext(
            browser()->GetProfile());
    return speedreader_service->IsAllowedForAllReadableSites();
  }
#endif  // BUILDFLAG(ENABLE_SPEEDREADER)

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  bool CruxNewsAreEnabled() {
    return crux_news::IsEnabled(browser()->GetProfile()->GetPrefs());
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_ADS)
  bool IsNotificationAdsEnabled() {
    return browser()->GetProfile()->GetPrefs()->GetBoolean(
        crux_ads::prefs::kNotificationsEnabled);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  void WaitForRewardsServiceInitialized() {
    auto* rewards_service = crux_rewards::RewardsServiceFactory::GetForProfile(
        browser()->GetProfile());
    TestRewardsServiceObserver observer;
    observer.WaitForServiceInitialized(rewards_service);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
};

IN_PROC_BROWSER_TEST_F(CruxSpeedFeatureProcessorBrowserTest, PRE_Default) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  WaitForRewardsServiceInitialized();
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)
}

IN_PROC_BROWSER_TEST_F(CruxSpeedFeatureProcessorBrowserTest, Default) {
#if BUILDFLAG(ENABLE_SPEEDREADER)
  EXPECT_TRUE(SpeedreaderIsEnabled());
#endif
#if BUILDFLAG(ENABLE_CRUX_ADS)
  EXPECT_TRUE(IsNotificationAdsEnabled());
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  EXPECT_TRUE(CruxNewsAreEnabled());
#endif
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  WaitForRewardsServiceInitialized();
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_AI_CHAT)
  auto* prefs = browser()->GetProfile()->GetPrefs();
  EXPECT_TRUE(ai_chat::IsAIChatEnabled(prefs));
  EXPECT_TRUE(ai_chat::HasUserOptedIn(prefs));
#endif
}

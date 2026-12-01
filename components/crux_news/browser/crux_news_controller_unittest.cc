// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_news/browser/crux_news_controller.h"

#include <memory>
#include <string>

#include "base/files/scoped_temp_dir.h"
#include "base/functional/bind.h"
#include "base/functional/callback_helpers.h"
#include "base/memory/weak_ptr.h"
#include "base/test/bind.h"
#include "base/test/scoped_feature_list.h"
#include "base/time/time.h"
#include "crux/components/crux_news/browser/direct_feed_fetcher.h"
#include "crux/components/crux_news/browser/test/wait_for_callback.h"
#include "crux/components/crux_news/browser/urls.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/features.h"
#include "crux/components/crux_news/common/p3a_pref_names.h"
#include "crux/components/crux_news/common/pref_names.h"
#include "crux/components/crux_policy/policy_initialization_waiter.h"
#include "crux/components/l10n/common/test/scoped_default_locale.h"
#include "components/history/core/browser/history_service.h"
#include "components/history/core/test/history_service_test_util.h"
#include "components/sync_preferences/testing_pref_service_syncable.h"
#include "content/public/test/browser_task_environment.h"
#include "net/http/http_status_code.h"
#include "services/network/public/cpp/resource_request.h"
#include "services/network/public/cpp/weak_wrapper_shared_url_loader_factory.h"
#include "services/network/test/test_url_loader_factory.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace crux_news {

namespace {

constexpr char kLocale[] = "en_NZ";

constexpr char kPublishersResponse[] = R"([
    {
        "publisher_id": "111",
        "publisher_name": "Test Publisher 1",
        "feed_url": "https://tp1.example.com/feed",
        "site_url": "https://tp1.example.com",
        "category": "Tech",
        "cover_url": "https://tp1.example.com/cover",
        "background_color": "#FF0000",
        "locales": [{
          "locale": "en_NZ",
          "channels": ["Top Sources", "Tech"]
        }],
        "enabled": false
    }])";

class TestDirectFeedFetcherDelegate : public DirectFeedFetcher::Delegate {
 public:
  ~TestDirectFeedFetcherDelegate() override = default;

  HTTPSUpgradeInfo GetURLHTTPSUpgradeInfo(const GURL& url) override {
    return HTTPSUpgradeInfo{.should_upgrade = false, .should_force = false};
  }

  base::WeakPtr<DirectFeedFetcher::Delegate> AsWeakPtr() override {
    return weak_ptr_factory_.GetWeakPtr();
  }

 private:
  base::WeakPtrFactory<TestDirectFeedFetcherDelegate> weak_ptr_factory_{this};
};

class TestControllerDelegate : public CruxNewsController::Delegate {
 public:
  ~TestControllerDelegate() override = default;
  void OpenSettings() override {}
  void CloseUI() override {}
};

}  // namespace

class CruxNewsControllerTest : public testing::Test {
 public:
  CruxNewsControllerTest() {
    // These tests exercise the FeedV2 code paths, which are gated behind
    // |kCruxNewsFeedUpdate|. That feature is disabled by default on Android,
    // so enable it explicitly to keep the tests platform independent.
    feature_list_.InitAndEnableFeature(features::kCruxNewsFeedUpdate);
  }
  ~CruxNewsControllerTest() override = default;

  void SetUp() override {
    ASSERT_TRUE(temp_dir_.CreateUniqueTempDir());

    prefs::RegisterProfilePrefs(pref_service_.registry());

    // Crux News starts out disabled, as it is for a user who hasn't opted in
    // yet.
    pref_service_.SetBoolean(prefs::kNewTabPageShowToday, true);
    pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, false);

    history_service_ =
        history::CreateHistoryService(temp_dir_.GetPath(), /*create_db=*/true);

    // Only respond to the sources request - we aren't interested in the feed
    // contents here, just in which subscriptions the feed was built from.
    test_url_loader_factory_.SetInterceptor(
        base::BindLambdaForTesting([this](const network::ResourceRequest& req) {
          const bool is_sources = req.url.spec() == GetSourcesUrl();
          test_url_loader_factory_.AddResponse(
              req.url.spec(), is_sources ? kPublishersResponse : "",
              is_sources ? net::HTTP_OK : net::HTTP_NOT_FOUND);
        }));

    CreateNewsController();
  }

 protected:
  static std::string GetSourcesUrl() {
    return "https://" + GetHostname() + "/sources." + kRegionUrlPart + "json";
  }

  void CreateNewsController(bool is_first_run = false,
                            base::Time first_run_time = base::Time()) {
    controller_ = std::make_unique<CruxNewsController>(
        &pref_service_,
        std::make_unique<crux_policy::PolicyInitializationWaiter>(
            /*policy_service=*/nullptr),
        history_service_.get(), test_url_loader_factory_.GetSafeWeakWrapper(),
        std::make_unique<TestDirectFeedFetcherDelegate>(),
        std::make_unique<TestControllerDelegate>(), is_first_run,
        first_run_time);
  }

  // Simulates the user opting in from the NTP. Note: this deliberately does
  // **not** wait for the resulting async work to finish, because the UI
  // requests the feed immediately after opting in.
  void OptIn() {
    controller_->SetConfiguration(
        mojom::Configuration::New(/*isOptedIn=*/true, /*showOnNTP=*/true,
                                  /*openArticlesInNewTab=*/true),
        base::DoNothing());
  }

  mojom::FeedV2Ptr GetFollowingFeed() {
    return std::get<0>(
        WaitForCallback(base::BindOnce(&CruxNewsController::GetFollowingFeed,
                                       base::Unretained(controller_.get()))));
  }

  mojom::FeedV2Ptr GetFeedV2() {
    return std::get<0>(WaitForCallback(base::BindOnce(
        &CruxNewsController::GetFeedV2, base::Unretained(controller_.get()))));
  }

  bool HasInitialSubscriptions() {
    return controller_->prefs().GetSubscriptions().channels().contains(kLocale);
  }

  // Declared before |task_environment_| so that it outlives the threads which
  // read the feature state.
  base::test::ScopedFeatureList feature_list_;

  // Declared before |task_environment_| so that it outlives it: destroying the
  // task environment flushes the thread pool, which is what lets the history
  // backend finish shutting down and release the files in here.
  base::ScopedTempDir temp_dir_;
  content::BrowserTaskEnvironment task_environment_{
      base::test::TaskEnvironment::TimeSource::MOCK_TIME};
  network::TestURLLoaderFactory test_url_loader_factory_;
  sync_preferences::TestingPrefServiceSyncable pref_service_;
  std::unique_ptr<history::HistoryService> history_service_;
  std::unique_ptr<CruxNewsController> controller_;

 private:
  const crux_l10n::test::ScopedDefaultLocale locale_{kLocale};
};

// Regression test for https://github.com/brave/brave-browser/issues/57691.
// Requesting the following feed immediately after opting in should wait for the
// initial "Top Sources" subscription to be created, instead of building a feed
// from an empty set of subscriptions and reporting to the UI that the user
// follows nothing.
TEST_F(CruxNewsControllerTest, GetFollowingFeedWaitsForInitialSubscriptions) {
  OptIn();
  ASSERT_FALSE(HasInitialSubscriptions());

  auto feed = GetFollowingFeed();

  EXPECT_TRUE(HasInitialSubscriptions());
  EXPECT_NE(mojom::FeedV2Error::NoFeeds, feed->error);
}

TEST_F(CruxNewsControllerTest, GetFeedV2WaitsForInitialSubscriptions) {
  OptIn();
  ASSERT_FALSE(HasInitialSubscriptions());

  auto feed = GetFeedV2();

  EXPECT_TRUE(HasInitialSubscriptions());
  EXPECT_NE(mojom::FeedV2Error::NoFeeds, feed->error);
}

TEST_F(CruxNewsControllerTest, GetFollowingFeedIsEmptyWhenDisabled) {
  auto feed = GetFollowingFeed();
  EXPECT_TRUE(feed->items.empty());
  EXPECT_FALSE(HasInitialSubscriptions());
}

TEST_F(CruxNewsControllerTest, GetFeedV2IsEmptyWhenDisabled) {
  auto feed = GetFeedV2();
  EXPECT_TRUE(feed->items.empty());
  EXPECT_FALSE(HasInitialSubscriptions());
}

TEST_F(CruxNewsControllerTest, FirstTimeUserOptsInWhenFeatureEnabled) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  ASSERT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));

  CreateNewsController(/*is_first_run=*/true, base::Time::Now());

  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, FirstTimeUserDoesNotOptInWhenFeatureDisabled) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures({features::kCruxNewsFeedUpdate},
                                 {features::kCruxNewsNewUserOptIn});

  controller_.reset();
  ASSERT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));

  CreateNewsController(/*is_first_run=*/true, base::Time::Now());

  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest,
       AutoOptInRevertsAfterRevertDelayWhenNewsNeverUsed) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptInTrial, true);

  CreateNewsController(/*is_first_run=*/false, base::Time::Now() - base::Days(31));

  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, AutoOptInDoesNotRevertWhenNewsWasUsed) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptInTrial, true);
  pref_service_.SetTime(p3a::prefs::kCruxNewsLastSessionTime,
                        base::Time::Now() - base::Days(10));

  CreateNewsController(/*is_first_run=*/false, base::Time::Now() - base::Days(31));

  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, AutoOptInDoesNotRevertBeforeRevertDelay) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptInTrial, true);

  CreateNewsController(/*is_first_run=*/false, base::Time::Now() - base::Days(10));

  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, AutoOptInRevertsWhenFirstRunTimeUnknown) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);
  pref_service_.SetBoolean(prefs::kCruxNewsOptInTrial, true);

  CreateNewsController(/*is_first_run=*/false, base::Time());

  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, RepeatedStartsBeforeRevertDelayKeepOptIn) {
  base::test::ScopedFeatureList feature_list;
  feature_list.InitWithFeatures(
      {features::kCruxNewsFeedUpdate, features::kCruxNewsNewUserOptIn}, {});

  controller_.reset();
  const base::Time first_run_time = base::Time::Now();
  CreateNewsController(/*is_first_run=*/true, first_run_time);
  ASSERT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  ASSERT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));

  for (int i = 0; i < 5; ++i) {
    controller_.reset();
    task_environment_.AdvanceClock(base::Days(5));
    CreateNewsController(/*is_first_run=*/false, first_run_time);

    EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
    EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
  }

  controller_.reset();
  task_environment_.AdvanceClock(base::Days(6));
  CreateNewsController(/*is_first_run=*/false, first_run_time);

  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));

  // Once reverted, further starts must not change anything.
  controller_.reset();
  task_environment_.AdvanceClock(base::Days(5));
  CreateNewsController(/*is_first_run=*/false, first_run_time);

  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

TEST_F(CruxNewsControllerTest, ManualOptInIsNotReverted) {
  controller_.reset();
  pref_service_.SetBoolean(prefs::kCruxNewsOptedIn, true);

  CreateNewsController(/*is_first_run=*/false, base::Time::Now() - base::Days(31));

  EXPECT_TRUE(pref_service_.GetBoolean(prefs::kCruxNewsOptedIn));
  EXPECT_FALSE(pref_service_.GetBoolean(prefs::kCruxNewsOptInTrial));
}

}  // namespace crux_news

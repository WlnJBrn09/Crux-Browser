// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/views/page_action/crux_news_page_action_controller.h"

#include <memory>
#include <vector>

#include "base/functional/callback_helpers.h"
#include "base/scoped_observation.h"
#include "crux/browser/crux_news/crux_news_tab_helper.h"
#include "crux/browser/ui/views/page_action/page_action_test_observer.h"
#include "crux/browser/ui/views/page_action/test_tab_interface.h"
#include "crux/components/crux_news/common/crux_news.mojom.h"
#include "crux/components/crux_news/common/pref_names.h"
#include "chrome/browser/ui/actions/chrome_action_id.h"
#include "chrome/browser/ui/browser_window/test/mock_browser_window_interface.h"
#include "chrome/browser/ui/page_action/page_action_controller.h"
#include "chrome/browser/ui/page_action/page_action_icon_type.h"
#include "chrome/browser/ui/page_action/page_action_model.h"
#include "chrome/browser/ui/page_action/page_action_model_observer.h"
#include "chrome/browser/ui/page_action/test_support/test_page_action_properties_provider.h"
#include "chrome/browser/ui/toolbar/pinned_toolbar/pinned_toolbar_actions_model.h"
#include "chrome/test/base/testing_profile.h"
#include "components/grit/crux_components_strings.h"
#include "components/prefs/pref_service.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "ui/actions/actions.h"
#include "ui/base/l10n/l10n_util.h"
#include "url/gurl.h"

using testing::Return;

namespace page_actions {

namespace {

crux_news::mojom::PublisherPtr MakePublisher(const GURL& feed_source,
                                              bool subscribed) {
  auto publisher = crux_news::mojom::Publisher::New();
  publisher->publisher_id = "test-publisher";
  publisher->type = crux_news::mojom::PublisherType::COMBINED_SOURCE;
  publisher->publisher_name = "Test Publisher";
  publisher->feed_source = feed_source;
  publisher->site_url = feed_source;
  publisher->user_enabled_status =
      subscribed ? crux_news::mojom::UserEnabled::ENABLED
                 : crux_news::mojom::UserEnabled::NOT_MODIFIED;
  return publisher;
}

}  // namespace

class CruxNewsPageActionControllerTest : public testing::Test {
 public:
  CruxNewsPageActionControllerTest()
      : properties_provider_(PageActionPropertiesMap{{
            kActionShowCruxNews,
            PageActionProperties{
                .histogram_name = "CruxNews",
                .type = PageActionIconType::kCruxNews,
            },
        }}) {}

  void SetUp() override {
    profile_.GetPrefs()->SetBoolean(crux_news::prefs::kCruxNewsOptedIn, true);
    profile_.GetPrefs()->SetBoolean(crux_news::prefs::kNewTabPageShowToday,
                                    true);

    ON_CALL(browser_window_, GetProfile()).WillByDefault(Return(&profile_));

    pinned_actions_model_ =
        std::make_unique<PinnedToolbarActionsModel>(&profile_);
    tab_interface_ =
        std::make_unique<TestTabInterface>(&profile_, base::DoNothing());
    ON_CALL(*tab_interface_, GetBrowserWindowInterface())
        .WillByDefault(Return(&browser_window_));
    tab_interface_->Activate();

    page_action_controller_ = std::make_unique<PageActionControllerImpl>(
        *tab_interface_, std::vector<actions::ActionId>{kActionShowCruxNews},
        properties_provider_, pinned_actions_model_.get());

    action_item_ = actions::ActionItem::Builder()
                       .SetActionId(kActionShowCruxNews)
                       .SetVisible(true)
                       .SetEnabled(true)
                       .Build();
    action_item_subscription_ =
        page_action_controller_->CreateActionItemSubscription(
            action_item_.get());

    page_action_controller_->AddObserver(kActionShowCruxNews, observation_);

    tab_helper_ = std::make_unique<CruxNewsTabHelper>(*tab_interface_);
    controller_ = std::make_unique<CruxNewsPageActionController>(
        *tab_interface_, *page_action_controller_);
    controller_->Init();
  }

  void TearDown() override {
    observation_.Reset();
    controller_.reset();
    tab_helper_.reset();
    action_item_subscription_ = base::CallbackListSubscription();
    action_item_.reset();
    page_action_controller_.reset();
    tab_interface_.reset();
    pinned_actions_model_.reset();
  }

  CruxNewsTabHelper* tab_helper() { return tab_helper_.get(); }

  TestTabInterface& tab_interface() { return *tab_interface_; }

  CruxNewsPageActionController* controller() { return controller_.get(); }
  const PageActionTestObserver& observer() const { return observer_; }
  PrefService* prefs() { return profile_.GetPrefs(); }

 private:
  content::BrowserTaskEnvironment task_environment_;
  TestPageActionPropertiesProvider properties_provider_;
  TestingProfile profile_;
  testing::NiceMock<MockBrowserWindowInterface> browser_window_;

  std::unique_ptr<PinnedToolbarActionsModel> pinned_actions_model_;
  std::unique_ptr<TestTabInterface> tab_interface_;
  std::unique_ptr<PageActionControllerImpl> page_action_controller_;
  std::unique_ptr<actions::ActionItem> action_item_;
  base::CallbackListSubscription action_item_subscription_;

  PageActionTestObserver observer_;
  base::ScopedObservation<PageActionModelInterface, PageActionModelObserver>
      observation_{&observer_};

  std::unique_ptr<CruxNewsTabHelper> tab_helper_;
  std::unique_ptr<CruxNewsPageActionController> controller_;
};

TEST_F(CruxNewsPageActionControllerTest, HiddenByDefault) {
  EXPECT_FALSE(observer().visible());
}

TEST_F(CruxNewsPageActionControllerTest, VisibleWithFeed) {
  tab_helper()->SetDefaultFeedForTesting(
      MakePublisher(GURL("https://example.com/feed"), /*subscribed=*/false));

  EXPECT_TRUE(observer().visible());
  EXPECT_EQ(observer().tooltip_text(),
            l10n_util::GetStringUTF16(IDS_CRUX_NEWS_ACTION_VIEW_TOOLTIP));
}

TEST_F(CruxNewsPageActionControllerTest, HiddenWhenNotOptedIn) {
  prefs()->SetBoolean(crux_news::prefs::kCruxNewsOptedIn, false);
  tab_helper()->SetDefaultFeedForTesting(
      MakePublisher(GURL("https://example.com/feed"), /*subscribed=*/true));

  EXPECT_FALSE(observer().visible());
}

TEST_F(CruxNewsPageActionControllerTest, HiddenAgainWhenFeedRemoved) {
  tab_helper()->SetDefaultFeedForTesting(
      MakePublisher(GURL("https://example.com/feed"), /*subscribed=*/false));
  ASSERT_TRUE(observer().visible());

  tab_helper()->SetDefaultFeedForTesting(nullptr);
  EXPECT_FALSE(observer().visible());
}

// The tab's contents can be swapped out - by tab discarding, or by a shared
// pinned tab being moved to another window. The tab helper follows the swapped
// in contents, which has no feed until it loads a page.
TEST_F(CruxNewsPageActionControllerTest, FollowsDiscardedContents) {
  tab_helper()->SetDefaultFeedForTesting(
      MakePublisher(GURL("https://example.com/feed"), /*subscribed=*/false));
  ASSERT_TRUE(observer().visible());

  // The swapped in contents has no feed, so the action hides.
  tab_interface().DiscardContents();
  EXPECT_FALSE(observer().visible());

  // The tab helper still drives the page action.
  tab_helper()->SetDefaultFeedForTesting(
      MakePublisher(GURL("https://example.com/new-feed"),
                    /*subscribed=*/false));
  EXPECT_TRUE(observer().visible());
}

TEST_F(CruxNewsPageActionControllerTest,
       ExecuteActionNoopWithoutToolbarButtonProvider) {
  controller()->ExecuteAction(/*toolbar_button_provider=*/nullptr,
                              /*item=*/nullptr);
}

}  // namespace page_actions

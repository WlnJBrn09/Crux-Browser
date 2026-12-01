// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_TAB_HELPER_H_
#define CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_TAB_HELPER_H_

#include <memory>
#include <string>
#include <vector>

#include "base/functional/callback.h"
#include "base/memory/weak_ptr.h"
#include "base/observer_list.h"
#include "base/observer_list_types.h"
#include "base/scoped_observation.h"
#include "crux/components/crux_news/browser/crux_news_controller.h"
#include "crux/components/crux_news/browser/crux_news_pref_manager.h"
#include "crux/components/crux_news/browser/publishers_controller.h"
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "chrome/browser/ui/tabs/contents_observing_tab_feature.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

static_assert(BUILDFLAG(ENABLE_CRUX_NEWS));

namespace content {
class RenderFrameHost;
}

namespace tabs {
class TabInterface;
}  // namespace tabs

// Finds the Crux News feeds of the page shown in a tab. Owned by
// CruxTabFeatures.
class CruxNewsTabHelper
    : public tabs::ContentsObservingTabFeature,
      public crux_news::CruxNewsPrefManager::PrefObserver {
 public:
  DECLARE_USER_DATA(CruxNewsTabHelper);

  struct FeedDetails {
    GURL feed_url;
    std::string title = "";
    bool subscribed = false;

    // The combined publisher id, if any. Empty string if not a combined
    // publisher.
    std::string combined_publisher_id = "";

    // Indicates whether we've requested this feed, so we don't request it
    // multiple times.
    bool requested_feed = false;

    FeedDetails();
    FeedDetails(const FeedDetails&) = delete;
    FeedDetails& operator=(const FeedDetails&) = delete;
    FeedDetails(FeedDetails&&);
    FeedDetails& operator=(FeedDetails&&);
    ~FeedDetails();
  };

  class PageFeedsObserver : public base::CheckedObserver {
   public:
    virtual void OnAvailableFeedsChanged(
        const std::vector<GURL>& feed_urls) = 0;
  };

  static CruxNewsTabHelper* From(tabs::TabInterface* tab);

  // Returns nullptr off the record.
  static std::unique_ptr<CruxNewsTabHelper> MaybeCreate(
      tabs::TabInterface& tab);

  explicit CruxNewsTabHelper(tabs::TabInterface& tab);
  CruxNewsTabHelper(const CruxNewsTabHelper&) = delete;
  CruxNewsTabHelper& operator=(const CruxNewsTabHelper&) = delete;

  ~CruxNewsTabHelper() override;

  const std::vector<GURL> GetAvailableFeedUrls();
  bool IsSubscribed(const GURL& feed_url);
  bool IsSubscribed();

  void ToggleSubscription(const GURL& feed_details);
  std::string GetTitleForFeedUrl(const GURL& url);

  void OnReceivedRssUrls(const GURL& site_url, std::vector<GURL> feed_urls);
  void OnFoundFeedData(const GURL& feed_url,
                       const GURL& site_url,
                       std::vector<crux_news::mojom::FeedSearchResultItemPtr>);

  void SetDefaultFeedForTesting(crux_news::mojom::PublisherPtr publisher);

  // Runs `callback` once the next DOMContentLoaded() of the primary main frame
  // has finished feed detection. The argument is whether a fetch was issued:
  // false when detection is skipped (the opt-in gate), otherwise true after
  // the feed URLs were received.
  void SetDetectionFinishedCallbackForTesting(
      base::OnceCallback<void(bool)> callback);

  void AddObserver(PageFeedsObserver* observer);
  void RemoveObserver(PageFeedsObserver* observer);

  // content::WebContentsObserver:
  void PrimaryPageChanged(content::Page& page) override;
  void DOMContentLoaded(content::RenderFrameHost* rfh) override;

  // crux_news::CruxNewsPrefManager::PrefObserver:
  void OnPublishersChanged() override;

 private:
  // tabs::ContentsObservingTabFeature:
  void OnDiscardContents(tabs::TabInterface* tab,
                         content::WebContents* old_contents,
                         content::WebContents* new_contents) override;

  // Forgets the feeds of the page that was shown.
  void ResetPageFeeds();

  bool ShouldFindFeeds();
  void OnRssLinksFetched(const GURL& site_url, std::vector<GURL> feed_urls);
  void NotifyDetectionFinished(bool fetched);
  void OnReceivedNewPublishers(crux_news::MojomPublishers publishers);
  void AvailableFeedsChanged();
  void UpdatePageFeed();

  raw_ptr<crux_news::CruxNewsController> controller_;

  std::vector<FeedDetails> rss_page_feeds_;

  base::OnceCallback<void(bool)> detection_finished_callback_for_testing_;

  // The (optional) publisher associated with this page from our
  // PublishersController. This may be duplicated by one of the
  // |rss_page_feeds_| so we should ensure we deduplicate based on |feed_url|.
  crux_news::mojom::PublisherPtr default_feed_ = nullptr;

  base::ObserverList<PageFeedsObserver> observers_;

  base::ScopedObservation<crux_news::CruxNewsPrefManager,
                          crux_news::CruxNewsPrefManager::PrefObserver>
      pref_observation_{this};

  ui::ScopedUnownedUserData<CruxNewsTabHelper> scoped_unowned_user_data_;

  base::WeakPtrFactory<CruxNewsTabHelper> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_CRUX_NEWS_CRUX_NEWS_TAB_HELPER_H_

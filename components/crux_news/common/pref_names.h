// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_NEWS_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_NEWS_COMMON_PREF_NAMES_H_

#include "crux/components/crux_news/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_NEWS));

class PrefService;
class PrefRegistrySimple;

namespace crux_news {
namespace prefs {

inline constexpr char kNewTabPageShowToday[] =
    "crux.new_tab_page.show_crux_news";
inline constexpr char kCruxNewsSources[] = "crux.today.sources";
inline constexpr char kCruxNewsChannels[] = "crux.news.channels";
inline constexpr char kCruxNewsDirectFeeds[] = "crux.today.userfeeds";
inline constexpr char kCruxNewsIntroDismissed[] =
    "crux.today.intro_dismissed";
inline constexpr char kCruxNewsOptedIn[] = "crux.today.opted_in";
// Set when a user is automatically opted in by the kCruxNewsNewUserOptIn
// feature. Cleared 30 days post-install.
inline constexpr char kCruxNewsOptInTrial[] = "crux.news.opt_in_trial";
inline constexpr char kShouldShowToolbarButton[] =
    "crux.today.should_show_toolbar_button";
inline constexpr char kCruxNewsOpenArticlesInNewTab[] =
    "crux.news.open-articles-in-new-tab";

// Used to enable/disable Crux News via a policy.
inline constexpr char kCruxNewsDisabledByPolicy[] =
    "crux.news.disabled_by_policy";

// Dictionary value keys
inline constexpr char kCruxNewsDirectFeedsKeyTitle[] = "title";
inline constexpr char kCruxNewsDirectFeedsKeySource[] = "source";

void RegisterProfilePrefs(PrefRegistrySimple* registry);

}  // namespace prefs

bool IsEnabled(PrefService* prefs);

}  // namespace crux_news

#endif  // CRUX_COMPONENTS_CRUX_NEWS_COMMON_PREF_NAMES_H_

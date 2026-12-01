/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_news/common/features.h"

#include "base/metrics/field_trial_params.h"
#include "build/buildflag.h"

namespace crux_news::features {

BASE_FEATURE(kCruxNewsCardPeekFeature,
             "CruxNewsCardPeek",
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxNewsSidebar, base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxNewsFeedUpdate,
#if BUILDFLAG(IS_ANDROID)
             base::FEATURE_DISABLED_BY_DEFAULT

#else
             base::FEATURE_ENABLED_BY_DEFAULT
#endif
);

BASE_FEATURE(kCruxNewsNewUserOptIn, base::FEATURE_DISABLED_BY_DEFAULT);
const base::FeatureParam<int> kCruxNewsMinBlockCards{&kCruxNewsFeedUpdate,
                                                      "min-block-cards", 1};

const base::FeatureParam<int> kCruxNewsMaxBlockCards{&kCruxNewsFeedUpdate,
                                                      "max-block-cards", 5};

const base::FeatureParam<double> kCruxNewsPopScoreHalfLife{
    &kCruxNewsFeedUpdate, "pop-score-half-life", 18};
const base::FeatureParam<double> kCruxNewsPopScoreMin{
    &kCruxNewsFeedUpdate, "pop-score-fallback", 0.5};

const base::FeatureParam<double> kCruxNewsInlineDiscoveryRatio{
    &kCruxNewsFeedUpdate, "inline-discovery-ratio", 0.1};

const base::FeatureParam<double> kCruxNewsSourceSubscribedBoost{
    &kCruxNewsFeedUpdate, "source-subscribed-boost", 1.0};
const base::FeatureParam<double> kCruxNewsChannelSubscribedBoost{
    &kCruxNewsFeedUpdate, "channel-subscribed-boost", 1.0};

const base::FeatureParam<double> kCruxNewsSourceVisitsMin{
    &kCruxNewsFeedUpdate, "source-visits-min", 0.2};

const base::FeatureParam<double> kCruxNewsCategoryTopicRatio{
    &kCruxNewsFeedUpdate, "category-topic-ratio", 0.5};

}  // namespace crux_news::features

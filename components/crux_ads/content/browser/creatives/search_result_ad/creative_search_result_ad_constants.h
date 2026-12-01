/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CONTENT_BROWSER_CREATIVES_SEARCH_RESULT_AD_CREATIVE_SEARCH_RESULT_AD_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CONTENT_BROWSER_CREATIVES_SEARCH_RESULT_AD_CREATIVE_SEARCH_RESULT_AD_CONSTANTS_H_

namespace crux_ads {

inline constexpr char kCreativeSearchResultAdsProductMojomEntityType[] =
    "Product";

inline constexpr char kCreativeSearchResultAdsMojomPropertyName[] = "creatives";

inline constexpr char kCreativeSearchResultAdMojomEntityType[] =
    "SearchResultAd";

// Creative ad.
inline constexpr char kCreativeAdPlacementIdPropertyName[] =
    "data-placement-id";
inline constexpr char kCreativeAdCreativeInstanceIdPropertyName[] =
    "data-creative-instance-id";
inline constexpr char kCreativeAdCreativeSetIdPropertyName[] =
    "data-creative-set-id";
inline constexpr char kCreativeAdCampaignIdPropertyName[] = "data-campaign-id";
inline constexpr char kCreativeAdAdvertiserIdPropertyName[] =
    "data-advertiser-id";
inline constexpr char kCreativeAdLandingPagePropertyName[] =
    "data-landing-page";
inline constexpr char kCreativeAdHeadlineTextPropertyName[] =
    "data-headline-text";
inline constexpr char kCreativeAdDescriptionPropertyName[] = "data-description";
inline constexpr char kCreativeAdRewardsValuePropertyName[] =
    "data-rewards-value";

// Campaign conversion.
inline constexpr char kCampaignConversionUrlPatternPropertyName[] =
    "data-conversion-url-pattern-value";
inline constexpr char kCampaignConversionObservationWindowPropertyName[] =
    "data-conversion-observation-window-value";

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CONTENT_BROWSER_CREATIVES_SEARCH_RESULT_AD_CREATIVE_SEARCH_RESULT_AD_CONSTANTS_H_

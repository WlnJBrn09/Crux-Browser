/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_NOTIFICATION_AD_MODEL_BASED_PREDICTOR_FEATURE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_NOTIFICATION_AD_MODEL_BASED_PREDICTOR_FEATURE_H_

#include "base/feature.h"
#include "base/metrics/field_trial_params.h"

namespace crux_ads {

BASE_DECLARE_FEATURE(kCreativeNotificationAdModelBasedPredictorFeature);

inline constexpr base::FeatureParam<double>
    kNotificationAdChildIntentSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "child_intent_segment_predictor_weight", 1.0};
inline constexpr base::FeatureParam<double>
    kNotificationAdParentIntentSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "parent_intent_segment_predictor_weight", 1.0};

inline constexpr base::FeatureParam<double>
    kNotificationAdChildLatentInterestSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "child_latent_interest_segment_predictor_weight", 1.0};
inline constexpr base::FeatureParam<double>
    kNotificationAdParentLatentInterestSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "parent_latent_interest_segment_predictor_weight", 1.0};

inline constexpr base::FeatureParam<double>
    kNotificationAdChildInterestSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "child_interest_segment_predictor_weight", 1.0};
inline constexpr base::FeatureParam<double>
    kNotificationAdParentInterestSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "parent_interest_segment_predictor_weight", 1.0};

inline constexpr base::FeatureParam<double>
    kNotificationAdUntargetedSegmentPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "untargeted_segment_predictor_weight", 0.0001};

inline constexpr base::FeatureParam<double>
    kNotificationAdLastSeenPredictorWeight{
        &kCreativeNotificationAdModelBasedPredictorFeature,
        "last_seen_ad_predictor_weight", 0.0};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_SERVING_PREDICTION_MODEL_BASED_CREATIVE_NOTIFICATION_AD_MODEL_BASED_PREDICTOR_FEATURE_H_

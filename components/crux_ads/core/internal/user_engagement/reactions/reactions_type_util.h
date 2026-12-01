/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_REACTIONS_REACTIONS_TYPE_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_REACTIONS_REACTIONS_TYPE_UTIL_H_

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

mojom::ReactionType ToggleLikedReactionType(
    mojom::ReactionType mojom_reaction_type);

mojom::ReactionType ToggleDislikedReactionType(
    mojom::ReactionType mojom_reaction_type);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_USER_ENGAGEMENT_REACTIONS_REACTIONS_TYPE_UTIL_H_

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PUBLISHER_PUBLISHER_STATUS_HELPER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PUBLISHER_PUBLISHER_STATUS_HELPER_H_

#include <vector>

#include "crux/components/crux_rewards/core/engine/rewards_callbacks.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace publisher {

using RefreshPublisherStatusCallback =
    base::OnceCallback<void(std::vector<mojom::PublisherInfoPtr>)>;

// Refreshes the publisher status for each entry in the specified list
void RefreshPublisherStatus(RewardsEngine& engine,
                            std::vector<mojom::PublisherInfoPtr>&& info_list,
                            RefreshPublisherStatusCallback callback);

}  // namespace publisher
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_PUBLISHER_PUBLISHER_STATUS_HELPER_H_

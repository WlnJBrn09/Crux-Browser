/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_rewards/core/engine/endpoint/bitflyer/bitflyer_server.h"

#include "crux/components/crux_rewards/core/engine/rewards_engine.h"

namespace crux_rewards::internal::endpoint {

BitflyerServer::BitflyerServer(RewardsEngine& engine)
    : get_balance_(engine), post_oauth_(engine) {}

BitflyerServer::~BitflyerServer() = default;

}  // namespace crux_rewards::internal::endpoint

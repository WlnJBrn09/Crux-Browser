/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_LOGGING_EVENT_LOG_UTIL_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_LOGGING_EVENT_LOG_UTIL_H_

#include <string>

#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"

namespace crux_rewards::internal {
namespace log {
std::string GetEventLogKeyForLinkingResult(mojom::ConnectExternalWalletResult);
}  // namespace log
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_LOGGING_EVENT_LOG_UTIL_H_

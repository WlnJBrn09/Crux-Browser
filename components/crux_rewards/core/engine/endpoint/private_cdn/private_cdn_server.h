/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_PRIVATE_CDN_PRIVATE_CDN_SERVER_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_PRIVATE_CDN_PRIVATE_CDN_SERVER_H_

#include "crux/components/crux_rewards/core/engine/endpoint/private_cdn/get_publisher/get_publisher.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace endpoint {

class PrivateCDNServer {
 public:
  explicit PrivateCDNServer(RewardsEngine& engine);
  ~PrivateCDNServer();

  private_cdn::GetPublisher& get_publisher() { return get_publisher_; }

 private:
  private_cdn::GetPublisher get_publisher_;
};

}  // namespace endpoint
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINT_PRIVATE_CDN_PRIVATE_CDN_SERVER_H_

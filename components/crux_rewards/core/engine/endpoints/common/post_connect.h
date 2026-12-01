/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_POST_CONNECT_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_POST_CONNECT_H_

#include <optional>
#include <string>
#include <vector>

#include "base/strings/cstring_view.h"
#include "crux/components/crux_rewards/core/engine/endpoints/request_builder.h"
#include "crux/components/crux_rewards/core/engine/endpoints/response_handler.h"
#include "crux/components/crux_rewards/core/engine/endpoints/result_for.h"
#include "crux/components/crux_rewards/core/mojom/rewards.mojom.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace endpoints {

class PostConnect;

template <>
struct ResultFor<PostConnect> {
  using Value = std::string;  // Country ID
  using Error = mojom::PostConnectError;
};

class PostConnect : public RequestBuilder, public ResponseHandler<PostConnect> {
 public:
  static Result ProcessResponse(RewardsEngine& engine,
                                const mojom::UrlResponse&);
  static mojom::ConnectExternalWalletResult ToConnectExternalWalletResult(
      const Result&);

  explicit PostConnect(RewardsEngine& engine);
  ~PostConnect() override;

 protected:
  virtual std::string Path(base::cstring_view payment_id) const = 0;

 private:
  std::optional<std::string> Url() const override;
  std::optional<std::vector<std::string>> Headers(
      const std::string& content) const override;
  std::string ContentType() const override;
};

}  // namespace endpoints
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_POST_CONNECT_H_

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_UPHOLD_POST_OAUTH_UPHOLD_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_UPHOLD_POST_OAUTH_UPHOLD_H_

#include <optional>
#include <string>
#include <vector>

#include "crux/components/crux_rewards/core/engine/endpoints/request_builder.h"
#include "crux/components/crux_rewards/core/engine/endpoints/response_handler.h"
#include "crux/components/crux_rewards/core/engine/endpoints/result_for.h"
#include "crux/components/crux_rewards/core/mojom/rewards_engine_internal.mojom.h"

// POST /oauth2/token
//
// Request body:
// code=bb50f9d4782fb86a4302ef18179033abb17c257f&grant_type=authorization_code
//
// clang-format off
// Response body:
// {
//   "access_token": "9fd84e43c803622cc65a63c6d380a47612d7d718",
//   "expires_in": 7775999,
//   "scope": "cards:read cards:write user:read transactions:transfer:application transactions:transfer:others",  // NOLINT
//   "token_type": "bearer"
// }
// clang-format on

namespace crux_rewards::internal {
class RewardsEngine;

namespace endpoints {

class PostOAuthUphold;

template <>
struct ResultFor<PostOAuthUphold> {
  using Value = std::string;  // access token
  using Error = mojom::PostOAuthUpholdError;
};

class PostOAuthUphold final : public RequestBuilder,
                              public ResponseHandler<PostOAuthUphold> {
 public:
  static Result ProcessResponse(RewardsEngine& engine,
                                const mojom::UrlResponse&);

  PostOAuthUphold(RewardsEngine& engine, const std::string& code);
  ~PostOAuthUphold() override;

 private:
  std::optional<std::string> Url() const override;
  std::optional<std::vector<std::string>> Headers(
      const std::string& content) const override;
  std::optional<std::string> Content() const override;
  std::string ContentType() const override;
  bool SkipLog() const override;

  std::string code_;
};

}  // namespace endpoints
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_UPHOLD_POST_OAUTH_UPHOLD_H_

/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_GET_TRANSACTION_STATUS_H_
#define CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_GET_TRANSACTION_STATUS_H_

#include <string>

#include "crux/components/crux_rewards/core/engine/endpoints/request_builder.h"

namespace crux_rewards::internal {
class RewardsEngine;

namespace endpoints {

class GetTransactionStatus : public RequestBuilder {
 public:
  GetTransactionStatus(RewardsEngine& engine,
                       std::string&& token,
                       std::string&& transaction_id);
  ~GetTransactionStatus() override;

 private:
  mojom::UrlMethod Method() const override;

 protected:
  std::string token_;
  std::string transaction_id_;
};

}  // namespace endpoints
}  // namespace crux_rewards::internal

#endif  // CRUX_COMPONENTS_CRUX_REWARDS_CORE_ENGINE_ENDPOINTS_COMMON_GET_TRANSACTION_STATUS_H_

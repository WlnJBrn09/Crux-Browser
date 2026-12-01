/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_rewards/core/engine/wallet_provider/zebpay/connect_zebpay_wallet.h"

#include <string>
#include <utility>

#include "base/check.h"
#include "crux/components/crux_rewards/core/engine/endpoints/crux/post_connect_zebpay.h"
#include "crux/components/crux_rewards/core/engine/endpoints/request_for.h"
#include "crux/components/crux_rewards/core/engine/global_constants.h"
#include "crux/components/crux_rewards/core/engine/rewards_engine.h"
#include "crux/components/crux_rewards/core/engine/util/environment_config.h"
#include "crux/components/crux_rewards/core/engine/util/url_helpers.h"
#include "crux/components/crux_rewards/core/engine/zebpay/zebpay.h"

using crux_rewards::internal::endpoints::PostConnectZebPay;
using crux_rewards::internal::endpoints::PostOAuthZebPay;
using crux_rewards::internal::endpoints::RequestFor;
using crux_rewards::internal::wallet_provider::ConnectExternalWallet;
using crux_rewards::mojom::ConnectExternalWalletResult;

namespace crux_rewards::internal::zebpay {

ConnectZebPayWallet::ConnectZebPayWallet(RewardsEngine& engine)
    : ConnectExternalWallet(engine) {}

ConnectZebPayWallet::~ConnectZebPayWallet() = default;

const char* ConnectZebPayWallet::WalletType() const {
  return constant::kWalletZebPay;
}

std::string ConnectZebPayWallet::GetOAuthLoginURL() const {
  auto& config = engine_->Get<EnvironmentConfig>();

  // Domain is arbitrary; only the path is used via PathForRequest() below.
  auto return_url =
      GURL("https://brave.com").Resolve("/connect/authorize/callback");

  return_url = AppendOrReplaceQueryParameters(
      return_url, {{"grant_type", "authorization_code"},
                   {"response_type", "code"},
                   {"scope", "openid profile"},
                   {"state", oauth_info_.one_time_string}});

  auto url = config.zebpay_oauth_url().Resolve("auth");

  url = net::AppendOrReplaceQueryParameter(url, "returnUrl",
                                           return_url.PathForRequest());

  return url.spec();
}

void ConnectZebPayWallet::Authorize(ConnectExternalWalletCallback callback) {
  DCHECK(!oauth_info_.code.empty());

  RequestFor<PostOAuthZebPay>(*engine_, oauth_info_.code)
      .Send(base::BindOnce(&ConnectZebPayWallet::OnAuthorize,
                           base::Unretained(this), std::move(callback)));
}

void ConnectZebPayWallet::OnAuthorize(
    ConnectExternalWalletCallback callback,
    endpoints::PostOAuthZebPay::Result&& result) const {
  if (!engine_->zebpay()->GetWalletIf({mojom::WalletStatus::kNotConnected,
                                       mojom::WalletStatus::kLoggedOut})) {
    return std::move(callback).Run(ConnectExternalWalletResult::kUnexpected);
  }

  if (!result.has_value()) {
    engine_->LogError(FROM_HERE)
        << "Couldn't exchange code for the access token";
    return std::move(callback).Run(ConnectExternalWalletResult::kUnexpected);
  }

  auto [access_token, linking_info, deposit_id] = std::move(result.value());

  auto on_connect = base::BindOnce(
      &ConnectZebPayWallet::OnConnect, base::Unretained(this),
      std::move(callback), std::move(access_token), std::move(deposit_id));

  RequestFor<PostConnectZebPay>(*engine_, std::move(linking_info))
      .Send(std::move(on_connect));
}

}  // namespace crux_rewards::internal::zebpay

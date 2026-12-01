/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ASSET_RATIO_RESPONSE_PARSER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ASSET_RATIO_RESPONSE_PARSER_H_

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"

namespace base {
class Value;
}  // namespace base

namespace crux_wallet {

// New API v1 response parser for /api/pricing/v1/getPrices
std::vector<mojom::AssetPricePtr> ParseAssetPrices(
    const base::Value& json_value);

bool ParseAssetPriceHistory(const base::Value& json_value,
                            std::vector<mojom::AssetTimePricePtr>* values);
std::optional<std::vector<mojom::CoinMarketPtr>> ParseCoinMarkets(
    const base::Value& json_value);

std::optional<std::string> ParseStripeBuyURL(const base::Value& json_value);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_ASSET_RATIO_RESPONSE_PARSER_H_

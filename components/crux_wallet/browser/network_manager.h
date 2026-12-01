/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_NETWORK_MANAGER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_NETWORK_MANAGER_H_

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/crux_wallet_types.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
class PrefService;
class GURL;

namespace crux_wallet {

class NetworkManager {
 public:
  explicit NetworkManager(PrefService* prefs);
  ~NetworkManager();
  NetworkManager(NetworkManager&) = delete;
  NetworkManager& operator=(NetworkManager&) = delete;

  static GURL GetUnstoppableDomainsRpcUrl(std::string_view chain_id);
  static GURL GetEnsRpcUrl();
  static GURL GetSnsRpcUrl();
  static std::vector<mojom::NetworkInfoPtr> GetAllKnownChains(
      mojom::CoinType coin);
  static mojom::NetworkInfoPtr GetKnownChain(std::string_view chain_id,
                                             mojom::CoinType coin);
  std::vector<mojom::NetworkInfoPtr> GetAllCustomChains(mojom::CoinType coin);
  std::vector<mojom::NetworkInfoPtr> GetAllChains();
  mojom::NetworkInfoPtr GetCustomChain(std::string_view chain_id,
                                       mojom::CoinType coin);
  mojom::NetworkInfoPtr GetChain(std::string_view chain_id,
                                 mojom::CoinType coin);
  bool IsPolkadotChain(std::string_view chain_id);
  bool KnownChainExists(std::string_view chain_id, mojom::CoinType coin);
  bool CustomChainExists(std::string_view custom_chain_id,
                         mojom::CoinType coin);
  std::vector<std::string> CustomChainsExist(

      const std::vector<std::string>& custom_chain_ids,
      mojom::CoinType coin);

  GURL GetNetworkURL(std::string_view chain_id, mojom::CoinType coin);
  GURL GetNetworkURL(mojom::CoinType coin,
                     const std::optional<url::Origin>& origin);

  bool IsEip1559Chain(std::string_view chain_id);
  void SetEip1559ForCustomChain(std::string_view chain_id,
                                std::optional<bool> is_eip1559);

  void AddCustomNetwork(const mojom::NetworkInfo& chain);

  void RemoveCustomNetwork(std::string_view chain_id, mojom::CoinType coin);

  std::vector<std::string> GetHiddenNetworks(mojom::CoinType coin);
  void AddHiddenNetwork(mojom::CoinType coin, std::string_view chain_id);
  void RemoveHiddenNetwork(mojom::CoinType coin, std::string_view chain_id);

  // Get/Set the current chain ID for coin from kCruxWalletSelectedNetworks
  // pref when origin is not presented. If origin is presented,
  // kCruxWalletSelectedNetworksPerOrigin will be used. In addition, if origin
  // is opaque, we will also fallback to kCruxWalletSelectedNetworks but it
  // will be read only, other non http/https scheme will fallback to r/w
  // kCruxWalletSelectedNetworks.
  std::string GetCurrentChainId(mojom::CoinType coin,
                                const std::optional<url::Origin>& origin);
  bool SetCurrentChainId(mojom::CoinType coin,
                         const std::optional<url::Origin>& origin,
                         std::string_view chain_id);

  void MigrateDeadNetwork(mojom::CoinType coin,
                          const std::string& chain_id,
                          const std::string& fallback_chain_id);

  void SetNetworkURLForTesting(const std::string& chain_id, GURL url);

 private:
  raw_ptr<PrefService> prefs_ = nullptr;

  std::map<std::string, GURL> network_url_for_testing_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_NETWORK_MANAGER_H_

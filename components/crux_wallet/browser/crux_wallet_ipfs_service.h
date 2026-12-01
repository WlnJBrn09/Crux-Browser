/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_IPFS_SERVICE_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_IPFS_SERVICE_H_

#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "components/prefs/pref_service.h"
#include "mojo/public/cpp/bindings/receiver_set.h"

namespace crux_wallet {

class CruxWalletIpfsService : public mojom::IpfsService {
 public:
  explicit CruxWalletIpfsService(PrefService* pref_service);
  ~CruxWalletIpfsService() override;

  CruxWalletIpfsService(const CruxWalletIpfsService&) = delete;
  CruxWalletIpfsService& operator=(const CruxWalletIpfsService&) = delete;

  void Bind(mojo::PendingReceiver<mojom::IpfsService> receiver);

  void TranslateToGatewayURL(const std::string& url,
                             TranslateToGatewayURLCallback callback) override;

  void ContentHashToCIDv1URL(const std::vector<uint8_t>& content_hash,
                             ContentHashToCIDv1URLCallback callback) override;

 private:
  mojo::ReceiverSet<mojom::IpfsService> receivers_;

  raw_ptr<PrefService> pref_service_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CRUX_WALLET_IPFS_SERVICE_H_

// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/components/crux_wallet/browser/crux_wallet_ipfs_service.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "crux/components/ipfs/ipfs_utils.h"

namespace crux_wallet {

CruxWalletIpfsService::CruxWalletIpfsService(PrefService* pref_service)
    : pref_service_(pref_service) {}

CruxWalletIpfsService::~CruxWalletIpfsService() = default;

void CruxWalletIpfsService::Bind(
    mojo::PendingReceiver<mojom::IpfsService> receiver) {
  receivers_.Add(this, std::move(receiver));
}

void CruxWalletIpfsService::TranslateToGatewayURL(
    const std::string& url,
    TranslateToGatewayURLCallback callback) {
  GURL new_url;
  if (ipfs::TranslateIPFSURI(GURL(url), &new_url, false)) {
    std::move(callback).Run(new_url.spec());
  } else {
    std::move(callback).Run(std::nullopt);
  }
}

void CruxWalletIpfsService::ContentHashToCIDv1URL(
    const std::vector<uint8_t>& content_hash,
    ContentHashToCIDv1URLCallback callback) {
  std::move(callback).Run(ipfs::ContentHashToCIDv1URL(content_hash).spec());
}

}  // namespace crux_wallet

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_NET_DECENTRALIZED_DNS_NETWORK_DELEGATE_HELPER_H_
#define CRUX_BROWSER_NET_DECENTRALIZED_DNS_NETWORK_DELEGATE_HELPER_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "base/types/expected.h"
#include "crux/browser/net/url_context.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "net/base/completion_once_callback.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

namespace decentralized_dns {

// Issue eth_call requests via Ethereum provider such as Infura to query
// decentralized DNS records, and redirect URL requests based on them.
template <template <typename> class T>
int OnBeforeURLRequest_DecentralizedDnsPreRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
template <template <typename> class T>
void OnBeforeURLRequest_UnstoppableDomainsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::optional<GURL>& url,
    crux_wallet::mojom::ProviderError error,
    const std::string& error_message);

template <template <typename> class T>
void OnBeforeURLRequest_EnsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::vector<uint8_t>& content_hash,
    bool require_offchain_consent,
    crux_wallet::mojom::ProviderError error,
    const std::string& error_message);

template <template <typename> class T>
void OnBeforeURLRequest_SnsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::optional<GURL>& url);
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

}  // namespace decentralized_dns

#endif  // CRUX_BROWSER_NET_DECENTRALIZED_DNS_NETWORK_DELEGATE_HELPER_H_

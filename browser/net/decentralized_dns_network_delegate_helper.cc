/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/decentralized_dns_network_delegate_helper.h"

#include <optional>
#include <utility>
#include <vector>

#include "base/check.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/browser/net/url_context.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/decentralized_dns/core/constants.h"
#include "crux/components/decentralized_dns/core/utils.h"
#include "crux/components/ipfs/ipfs_utils.h"
#include "chrome/browser/browser_process.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/browser_thread.h"
#include "net/base/net_errors.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));

namespace {

bool IsValidDecentralizedDnsRedirectUrl(const GURL& url) {
  return url.is_valid() && url.SchemeIsHTTPOrHTTPS();
}

}  // namespace

namespace decentralized_dns {

template <template <typename> class T>
int OnBeforeURLRequest_DecentralizedDnsPreRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  DCHECK(ctx);
  DCHECK(!next_callback.is_null());

  if (!ctx->browser_context() || ctx->browser_context()->IsOffTheRecord() ||
      !g_browser_process) {
    return net::OK;
  }

  // Check if Crux Wallet is disabled by policy - if so, disable decentralized
  // DNS
  auto* prefs = user_prefs::UserPrefs::Get(ctx->browser_context());
  if (!crux_wallet::IsAllowed(prefs)) {
    return net::OK;
  }

  auto* crux_wallet_service =
      crux_wallet::CruxWalletServiceFactory::GetServiceForContext(
          ctx->browser_context());
  if (!crux_wallet_service) {
    return net::OK;
  }

  auto* json_rpc_service = crux_wallet_service->json_rpc_service();
  CHECK(json_rpc_service);

  if (IsUnstoppableDomainsTLD(ctx->request_url().host()) &&
      IsUnstoppableDomainsResolveMethodEnabled(
          g_browser_process->local_state())) {
    json_rpc_service->UnstoppableDomainsResolveDns(
        std::string(ctx->request_url().host()),
        base::BindOnce(&OnBeforeURLRequest_UnstoppableDomainsRedirectWork<T>,
                       next_callback, ctx));

    return net::ERR_IO_PENDING;
  }

  if (IsENSTLD(ctx->request_url().host()) &&
      IsENSResolveMethodEnabled(g_browser_process->local_state())) {
    json_rpc_service->EnsGetContentHash(
        std::string(ctx->request_url().host()),
        base::BindOnce(&OnBeforeURLRequest_EnsRedirectWork<T>, next_callback,
                       ctx));

    return net::ERR_IO_PENDING;
  }

  if (IsSnsTLD(ctx->request_url().host()) &&
      IsSnsResolveMethodEnabled(g_browser_process->local_state())) {
    json_rpc_service->SnsResolveHost(
        std::string(ctx->request_url().host()),
        base::BindOnce(&OnBeforeURLRequest_SnsRedirectWork<T>, next_callback,
                       ctx));

    return net::ERR_IO_PENDING;
  }

  return net::OK;
}

template <template <typename> class T>
void OnBeforeURLRequest_EnsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::vector<uint8_t>& content_hash,
    bool require_offchain_consent,
    crux_wallet::mojom::ProviderError error,
    const std::string& error_message) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  DCHECK(!next_callback.is_null());

  if (!ctx || error != crux_wallet::mojom::ProviderError::kSuccess) {
    next_callback.Run();
    return;
  }

  if (require_offchain_consent) {
    ctx->set_pending_error(net::ERR_ENS_OFFCHAIN_LOOKUP_NOT_SELECTED);
    next_callback.Run();
    return;
  }

  GURL resolved_ipfs_uri;
  GURL ipfs_uri = ipfs::ContentHashToCIDv1URL(content_hash);
  if (ipfs_uri.is_valid() &&
      ipfs::TranslateIPFSURI(ipfs_uri, &resolved_ipfs_uri, true)) {
    if (IsValidDecentralizedDnsRedirectUrl(resolved_ipfs_uri)) {
      ctx->set_new_url_spec(resolved_ipfs_uri.spec());
    }
  }

  next_callback.Run();
}

template <template <typename> class T>
void OnBeforeURLRequest_SnsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::optional<GURL>& url) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (ctx && url.has_value() && IsValidDecentralizedDnsRedirectUrl(*url)) {
    ctx->set_new_url_spec(url->spec());
  }

  if (!next_callback.is_null()) {
    next_callback.Run();
  }
}

template <template <typename> class T>
void OnBeforeURLRequest_UnstoppableDomainsRedirectWork(
    const crux::ResponseCallback& next_callback,
    T<crux::CruxRequestInfo> ctx,
    const std::optional<GURL>& url,
    crux_wallet::mojom::ProviderError error,
    const std::string& error_message) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (ctx && error == crux_wallet::mojom::ProviderError::kSuccess && url &&
      IsValidDecentralizedDnsRedirectUrl(*url)) {
    ctx->set_new_url_spec(url->spec());
  }

  if (!next_callback.is_null()) {
    next_callback.Run();
  }
}

template int OnBeforeURLRequest_DecentralizedDnsPreRedirectWork<
    std::shared_ptr>(const crux::ResponseCallback& next_callback,
                     std::shared_ptr<crux::CruxRequestInfo> ctx);

template int OnBeforeURLRequest_DecentralizedDnsPreRedirectWork<base::WeakPtr>(
    const crux::ResponseCallback& next_callback,
    base::WeakPtr<crux::CruxRequestInfo> ctx);

}  // namespace decentralized_dns

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_service_key_network_delegate_helper.h"

#include <string>
#include <string_view>
#include <vector>

#include "base/containers/fixed_flat_set.h"
#include "base/no_destructor.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_search/common/buildflags/buildflags.h"
#include "crux/components/crux_service_keys/crux_service_key_utils.h"
#include "crux/components/constants/crux_services_key.h"
#include "crux/components/constants/network_constants.h"
#include "crux/components/update_client/buildflags.h"
#include "net/base/net_errors.h"
#include "net/http/http_request_headers.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/crux_domains/urls.h"
#endif

namespace crux {

namespace {

constexpr char kCruxServiceSignatureHeader[] = "CruxServiceSignature";
constexpr auto kSearchDomains = base::MakeFixedFlatSet<std::string_view>(
    {"search.brave.com", "search.brave.software"});

}  // namespace

template <template <typename> class T>
int OnBeforeStartTransaction_BraveServiceKey(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    T<CruxRequestInfo> ctx) {
  static const base::NoDestructor<std::vector<std::string>> allowed_domains{{
      kExtensionUpdaterDomain,
      std::string(GURL(BUILDFLAG(UPDATER_DEV_ENDPOINT)).host()),
      std::string(GURL(BUILDFLAG(UPDATER_PROD_ENDPOINT)).host()),
// Gate3 is used by both Rewards and Wallet, but only Rewards OAuth requests
// go through this network delegate path. Wallet gate3 requests use
// APIRequestHelper which adds the services key explicitly.
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
      std::string(crux_domains::GetGate3URL().host()),
#endif
  }};

  const GURL& url = ctx->request_url();

  if (url.SchemeIs(url::kHttpsScheme)) {
    const bool is_search_domain = kSearchDomains.contains(url.host());
    if (is_search_domain ||
        std::any_of(
            allowed_domains->begin(), allowed_domains->end(),
            [&url](const auto& domain) { return url.DomainIs(domain); })) {
      headers->SetHeader(kCruxServicesKeyHeader,
                         BUILDFLAG(CRUX_SERVICES_KEY));
    }
    if (is_search_domain) {
      const auto [_, signature] = crux_service_keys::GetAuthorizationHeader(
          BUILDFLAG(SERVICE_KEY_SEARCH), /*headers=*/{}, url, ctx->method(),
          {"(request-target)"});
      headers->SetHeader(kCruxServiceSignatureHeader, signature);
    }
  }
  return net::OK;
}

template int OnBeforeStartTransaction_BraveServiceKey<std::shared_ptr>(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    std::shared_ptr<CruxRequestInfo> ctx);

template int OnBeforeStartTransaction_BraveServiceKey<base::WeakPtr>(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    base::WeakPtr<CruxRequestInfo> ctx);

}  // namespace crux

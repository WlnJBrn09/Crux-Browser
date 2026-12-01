/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_request_handler_impl.h"

#include <algorithm>
#include <memory>
#include <utility>

#include "base/check.h"
#include "base/feature_list.h"
#include "base/memory/scoped_refptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/net/crux_ad_block_csp_network_delegate_helper.h"
#include "crux/browser/net/crux_ad_block_tp_network_delegate_helper.h"
#include "crux/browser/net/crux_common_static_redirect_network_delegate_helper.h"
#include "crux/browser/net/crux_reduce_language_network_delegate_helper.h"
#include "crux/browser/net/crux_service_key_network_delegate_helper.h"
#include "crux/browser/net/crux_site_hacks_network_delegate_helper.h"
#include "crux/browser/net/crux_stp_util.h"
#include "crux/browser/net/crux_user_agent_network_delegate_helper.h"
#include "crux/browser/net/global_privacy_control_network_delegate_helper.h"
#include "crux/browser/net/url_context.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "content/public/browser/browser_task_traits.h"
#include "content/public/browser/browser_thread.h"
#include "content/public/common/url_constants.h"
#include "extensions/buildflags/buildflags.h"
#include "extensions/common/constants.h"
#include "net/base/features.h"
#include "net/base/net_errors.h"
#include "third_party/blink/public/common/features.h"

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/net/search_ads_header_network_delegate_helper.h"
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/net/decentralized_dns_network_delegate_helper.h"
#endif

template <template <typename> class T>
static bool IsInternalScheme(T<crux::CruxRequestInfo> ctx) {
  DCHECK(ctx);
#if BUILDFLAG(ENABLE_EXTENSIONS)
  if (ctx->request_url().SchemeIs(extensions::kExtensionScheme)) {
    return true;
  }
#endif
  return ctx->request_url().SchemeIs(content::kChromeUIScheme);
}

template <template <typename> class T>
CruxRequestHandlerImpl<T>::CruxRequestHandlerImpl() {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  SetupCallbacks();
}

template <template <typename> class T>
CruxRequestHandlerImpl<T>::~CruxRequestHandlerImpl() = default;

template <template <typename> class T>
void CruxRequestHandlerImpl<T>::SetupCallbacks() {
  crux::OnBeforeURLRequestCallback callback =
      base::BindRepeating(crux::OnBeforeURLRequest_SiteHacksWork<T>);
  before_url_request_callbacks_.push_back(callback);

  callback = base::BindRepeating(crux::OnBeforeURLRequest_AdBlockTPPreWork<T>);
  before_url_request_callbacks_.push_back(callback);

  callback = base::BindRepeating(
      crux::OnBeforeURLRequest_CommonStaticRedirectWork<T>);
  before_url_request_callbacks_.push_back(callback);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  callback = base::BindRepeating(
      decentralized_dns::OnBeforeURLRequest_DecentralizedDnsPreRedirectWork<T>);
  before_url_request_callbacks_.push_back(callback);
#endif

  crux::OnBeforeStartTransactionCallback start_transaction_callback =
      base::BindRepeating(crux::OnBeforeStartTransaction_SiteHacksWork<T>);
  before_start_transaction_callbacks_.push_back(start_transaction_callback);

  if (base::FeatureList::IsEnabled(
          crux_user_agent::features::kUseCruxUserAgent)) {
    start_transaction_callback =
        base::BindRepeating(crux::OnBeforeStartTransaction_UserAgentWork<T>);
    before_start_transaction_callbacks_.push_back(start_transaction_callback);
  }

  if (base::FeatureList::IsEnabled(
          blink::features::kCruxGlobalPrivacyControl)) {
    start_transaction_callback = base::BindRepeating(
        crux::OnBeforeStartTransaction_GlobalPrivacyControlWork<T>);
    before_start_transaction_callbacks_.push_back(start_transaction_callback);
  }

  start_transaction_callback =
      base::BindRepeating(crux::OnBeforeStartTransaction_BraveServiceKey<T>);
  before_start_transaction_callbacks_.push_back(start_transaction_callback);

  if (base::FeatureList::IsEnabled(
          crux_shields::features::kCruxReduceLanguage)) {
    start_transaction_callback = base::BindRepeating(
        crux::OnBeforeStartTransaction_ReduceLanguageWork<T>);
    before_start_transaction_callbacks_.push_back(start_transaction_callback);
  }

#if BUILDFLAG(ENABLE_CRUX_ADS)
  start_transaction_callback =
      base::BindRepeating(crux::OnBeforeStartTransaction_SearchAdsHeader<T>);
  before_start_transaction_callbacks_.push_back(start_transaction_callback);
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

  if (base::FeatureList::IsEnabled(
          ::crux_shields::features::kCruxAdblockCspRules)) {
    crux::OnHeadersReceivedCallback headers_received_callback2 =
        base::BindRepeating(crux::OnHeadersReceived_AdBlockCspWork<T>);
    headers_received_callbacks_.push_back(headers_received_callback2);
  }
}

template <template <typename> class T>
bool CruxRequestHandlerImpl<T>::IsRequestIdentifierValid(
    uint64_t request_identifier) {
  return callbacks_.contains(request_identifier);
}

template <template <typename> class T>
int CruxRequestHandlerImpl<T>::OnBeforeURLRequest(
    T<crux::CruxRequestInfo> ctx,
    net::CompletionOnceCallback callback,
    GURL* new_url) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (!ctx || before_url_request_callbacks_.empty() || IsInternalScheme(ctx)) {
    return net::OK;
  }
  ctx->set_new_url(new_url);
  ctx->set_event_type(crux::kOnBeforeRequest);
  callbacks_[ctx->request_identifier()] = std::move(callback);
  RunNextCallback(ctx);
  return net::ERR_IO_PENDING;
}

template <template <typename> class T>
int CruxRequestHandlerImpl<T>::OnBeforeStartTransaction(
    T<crux::CruxRequestInfo> ctx,
    net::CompletionOnceCallback callback,
    net::HttpRequestHeaders* headers) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (!ctx || before_start_transaction_callbacks_.empty() ||
      IsInternalScheme(ctx)) {
    return net::OK;
  }
  ctx->set_event_type(crux::kOnBeforeStartTransaction);
  ctx->set_headers(headers);
  callbacks_[ctx->request_identifier()] = std::move(callback);
  RunNextCallback(ctx);
  return net::ERR_IO_PENDING;
}

template <template <typename> class T>
int CruxRequestHandlerImpl<T>::OnHeadersReceived(
    T<crux::CruxRequestInfo> ctx,
    net::CompletionOnceCallback callback,
    const net::HttpResponseHeaders* original_response_headers,
    scoped_refptr<net::HttpResponseHeaders>* override_response_headers,
    GURL* allowed_unsafe_redirect_url) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (!ctx) {
    return net::OK;
  }
  if (!ctx->tab_origin().is_empty()) {
    crux::RemoveTrackableSecurityHeadersForThirdParty(
        ctx->request_url(), url::Origin::Create(ctx->tab_origin()),
        original_response_headers, override_response_headers);
  }

  if (headers_received_callbacks_.empty() &&
      !ctx->request_url().SchemeIs(content::kChromeUIScheme)) {
    // TODO(bsclifton): can this be removed?
    // Extension scheme not excluded since crux_webtorrent needs it.
    return net::OK;
  }

  callbacks_[ctx->request_identifier()] = std::move(callback);
  ctx->set_event_type(crux::kOnHeadersReceived);
  ctx->set_original_response_headers(original_response_headers);
  ctx->set_override_response_headers(override_response_headers);
  ctx->set_allowed_unsafe_redirect_url(allowed_unsafe_redirect_url);

  RunNextCallback(ctx);
  return net::ERR_IO_PENDING;
}

template <template <typename> class T>
void CruxRequestHandlerImpl<T>::OnURLRequestDestroyed(
    T<crux::CruxRequestInfo> ctx) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  DCHECK(ctx);
  auto it = callbacks_.find(ctx->request_identifier());
  if (it != callbacks_.end()) {
    callbacks_.erase(it);
  }
}

template <template <typename> class T>
void CruxRequestHandlerImpl<T>::RunCallbackForRequestIdentifier(
    uint64_t request_identifier,
    int rv) {
  std::map<uint64_t, net::CompletionOnceCallback>::iterator it =
      callbacks_.find(request_identifier);
  // We intentionally do the async call to maintain the proper flow
  // of URLLoader callbacks.
  content::GetUIThreadTaskRunner({})->PostTask(
      FROM_HERE, base::BindOnce(std::move(it->second), rv));
}

// TODO(iefremov): Merge all callback containers into one and run only one loop
// instead of many (issues/5574).
template <template <typename> class T>
void CruxRequestHandlerImpl<T>::RunNextCallback(
    T<crux::CruxRequestInfo> ctx) {
  DCHECK_CURRENTLY_ON(content::BrowserThread::UI);
  if (!ctx) {
    return;
  }

  if (!callbacks_.contains(ctx->request_identifier())) {
    return;
  }

  if (ctx->pending_error().has_value()) {
    RunCallbackForRequestIdentifier(ctx->request_identifier(),
                                    ctx->pending_error().value());
    return;
  }

  // Continue processing callbacks until we hit one that returns PENDING
  int rv = net::OK;

  if (ctx->event_type() == crux::kOnBeforeRequest) {
    while (before_url_request_callbacks_.size() !=
           ctx->next_url_request_index()) {
      const size_t index = ctx->next_url_request_index();
      ctx->set_next_url_request_index(index + 1);
      crux::OnBeforeURLRequestCallback callback =
          before_url_request_callbacks_[index];
      crux::ResponseCallback next_callback =
          base::BindRepeating(&CruxRequestHandlerImpl::RunNextCallback,
                              weak_factory_.GetWeakPtr(), ctx);
      rv = callback.Run(next_callback, ctx);
      if (rv == net::ERR_IO_PENDING) {
        return;
      }
      if (rv != net::OK) {
        break;
      }
    }
  } else if (ctx->event_type() == crux::kOnBeforeStartTransaction) {
    while (before_start_transaction_callbacks_.size() !=
           ctx->next_url_request_index()) {
      const size_t index = ctx->next_url_request_index();
      ctx->set_next_url_request_index(index + 1);
      crux::OnBeforeStartTransactionCallback callback =
          before_start_transaction_callbacks_[index];
      crux::ResponseCallback next_callback =
          base::BindRepeating(&CruxRequestHandlerImpl::RunNextCallback,
                              weak_factory_.GetWeakPtr(), ctx);
      rv = callback.Run(ctx->headers(), next_callback, ctx);
      if (rv == net::ERR_IO_PENDING) {
        return;
      }
      if (rv != net::OK) {
        break;
      }
    }
  } else if (ctx->event_type() == crux::kOnHeadersReceived) {
    while (headers_received_callbacks_.size() !=
           ctx->next_url_request_index()) {
      const size_t index = ctx->next_url_request_index();
      ctx->set_next_url_request_index(index + 1);
      crux::OnHeadersReceivedCallback callback =
          headers_received_callbacks_[index];
      crux::ResponseCallback next_callback =
          base::BindRepeating(&CruxRequestHandlerImpl::RunNextCallback,
                              weak_factory_.GetWeakPtr(), ctx);
      rv = callback.Run(ctx->original_response_headers(),
                        ctx->override_response_headers(),
                        ctx->allowed_unsafe_redirect_url(), next_callback, ctx);
      if (rv == net::ERR_IO_PENDING) {
        return;
      }
      if (rv != net::OK) {
        break;
      }
    }
  }

  if (rv != net::OK) {
    RunCallbackForRequestIdentifier(ctx->request_identifier(), rv);
    return;
  }

  if (ctx->event_type() == crux::kOnBeforeRequest) {
    if (!ctx->new_url_spec().empty() &&
        (ctx->new_url_spec() != ctx->request_url().spec()) &&
        IsRequestIdentifierValid(ctx->request_identifier())) {
      *ctx->new_url() = GURL(ctx->new_url_spec());
    }
    if (ctx->blocked_by() == crux::kAdBlocked ||
        ctx->blocked_by() == crux::kOtherBlocked) {
      if (!ctx->ShouldMockRequest()) {
        RunCallbackForRequestIdentifier(ctx->request_identifier(),
                                        net::ERR_BLOCKED_BY_CLIENT);
        return;
      }
    }
  }
  RunCallbackForRequestIdentifier(ctx->request_identifier(), rv);
}

template class CruxRequestHandlerImpl<std::shared_ptr>;
template class CruxRequestHandlerImpl<base::WeakPtr>;

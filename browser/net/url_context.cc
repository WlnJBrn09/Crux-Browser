/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/url_context.h"

#include <memory>
#include <string>

#include "base/notreached.h"
#include "crux/browser/crux_shields/crux_shields_web_contents_observer.h"
#include "crux/components/crux_shields/content/browser/crux_shields_util.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "content/public/browser/render_frame_host.h"
#include "net/base/isolation_info.h"
#include "services/network/public/cpp/resource_request.h"
#include "url/origin.h"

namespace crux {

namespace {

// Worker URLLoader factories cover worker script loads and fetch/XHR-style
// requests made by workers. Worker WebSocket handshakes are handled by
// CruxProxyingWebSocket instead. These URLLoader factories can be created
// without a RenderFrameHost, and requests made through them do not always carry
// TrustedParams. Use the context captured when those factories were created as
// a fallback. Other factory types already get their context from the request or
// frame; retaining that path avoids changing their behavior when a factory is
// reused or a request redirects.
bool ShouldUseFactoryURLLoaderContext(
    content::ContentBrowserClient::URLLoaderFactoryType type) {
  using URLLoaderFactoryType =
      content::ContentBrowserClient::URLLoaderFactoryType;
  switch (type) {
    case URLLoaderFactoryType::kWorkerMainResource:
    case URLLoaderFactoryType::kWorkerSubResource:
    case URLLoaderFactoryType::kServiceWorkerScript:
    case URLLoaderFactoryType::kServiceWorkerSubResource:
      return true;
    case URLLoaderFactoryType::kNavigation:
    case URLLoaderFactoryType::kDownload:
    case URLLoaderFactoryType::kDocumentSubResource:
    case URLLoaderFactoryType::kPrefetch:
    case URLLoaderFactoryType::kDevTools:
    case URLLoaderFactoryType::kEarlyHints:
      return false;
  }
  NOTREACHED();
}

std::string GetUploadData(const network::ResourceRequest& request) {
  std::string upload_data;
  if (!request.request_body) {
    return {};
  }
  const auto* elements = request.request_body->elements();
  for (const network::DataElement& element : *elements) {
    if (element.type() == network::mojom::DataElementDataView::Tag::kBytes) {
      const auto& bytes = element.As<network::DataElementBytes>().bytes();
      upload_data.append(bytes.begin(), bytes.end());
    }
  }

  return upload_data;
}

}  // namespace

CruxRequestInfo::CruxRequestInfo() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
}

CruxRequestInfo::CruxRequestInfo(const GURL& url) : request_url_(url) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
}

CruxRequestInfo::~CruxRequestInfo() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
}

// Getters and setters with sequence checking
const std::string& CruxRequestInfo::method() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return method_;
}

void CruxRequestInfo::set_method(const std::string& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  method_ = value;
}

const GURL& CruxRequestInfo::request_url() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return request_url_;
}

void CruxRequestInfo::set_request_url(const GURL& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  request_url_ = value;
}

const GURL& CruxRequestInfo::tab_origin() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return tab_origin_;
}

void CruxRequestInfo::set_tab_origin(const GURL& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  tab_origin_ = value;
}

const GURL& CruxRequestInfo::tab_url() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return tab_url_;
}

void CruxRequestInfo::set_tab_url(const GURL& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  tab_url_ = value;
}

const std::optional<url::Origin>& CruxRequestInfo::request_initiator() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return request_initiator_;
}

void CruxRequestInfo::set_request_initiator(
    const std::optional<url::Origin>& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  request_initiator_ = value;
}

bool CruxRequestInfo::internal_redirect() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return internal_redirect_;
}

void CruxRequestInfo::set_internal_redirect(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  internal_redirect_ = value;
}

const GURL& CruxRequestInfo::redirect_source() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return redirect_source_;
}

void CruxRequestInfo::set_redirect_source(const GURL& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  redirect_source_ = value;
}

const GURL& CruxRequestInfo::referrer() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return referrer_;
}

void CruxRequestInfo::set_referrer(const GURL& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  referrer_ = value;
}

net::ReferrerPolicy CruxRequestInfo::referrer_policy() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return referrer_policy_;
}

void CruxRequestInfo::set_referrer_policy(net::ReferrerPolicy value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  referrer_policy_ = value;
}

const std::optional<GURL>& CruxRequestInfo::new_referrer() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return new_referrer_;
}

void CruxRequestInfo::set_new_referrer(const std::optional<GURL>& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  new_referrer_ = value;
}

const std::optional<int>& CruxRequestInfo::pending_error() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return pending_error_;
}

void CruxRequestInfo::set_pending_error(const std::optional<int>& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  pending_error_ = value;
}

const std::string& CruxRequestInfo::new_url_spec() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return new_url_spec_;
}

void CruxRequestInfo::set_new_url_spec(const std::string& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  new_url_spec_ = value;
}

bool CruxRequestInfo::allow_crux_shields() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return allow_crux_shields_;
}

void CruxRequestInfo::set_allow_crux_shields(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  allow_crux_shields_ = value;
}

bool CruxRequestInfo::allow_ads() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return allow_ads_;
}

void CruxRequestInfo::set_allow_ads(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  allow_ads_ = value;
}

bool CruxRequestInfo::aggressive_blocking() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return aggressive_blocking_;
}

void CruxRequestInfo::set_aggressive_blocking(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  aggressive_blocking_ = value;
}

bool CruxRequestInfo::allow_http_upgradable_resource() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return allow_http_upgradable_resource_;
}

void CruxRequestInfo::set_allow_http_upgradable_resource(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  allow_http_upgradable_resource_ = value;
}

bool CruxRequestInfo::allow_referrers() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return allow_referrers_;
}

void CruxRequestInfo::set_allow_referrers(bool value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  allow_referrers_ = value;
}

const content::GlobalRenderFrameHostToken&
CruxRequestInfo::render_frame_token() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return render_frame_token_;
}

void CruxRequestInfo::set_render_frame_token(
    const content::GlobalRenderFrameHostToken& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  render_frame_token_ = value;
}

uint64_t CruxRequestInfo::request_identifier() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return request_identifier_;
}

void CruxRequestInfo::set_request_identifier(uint64_t value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  request_identifier_ = value;
}

size_t CruxRequestInfo::next_url_request_index() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return next_url_request_index_;
}

void CruxRequestInfo::set_next_url_request_index(size_t value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  next_url_request_index_ = value;
}

content::BrowserContext* CruxRequestInfo::browser_context() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return browser_context_;
}

void CruxRequestInfo::set_browser_context(content::BrowserContext* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  browser_context_ = value;
}

net::HttpRequestHeaders* CruxRequestInfo::headers() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return headers_;
}

void CruxRequestInfo::set_headers(net::HttpRequestHeaders* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  headers_ = value;
}

const std::set<std::string>& CruxRequestInfo::modified_headers() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return modified_headers_;
}

std::set<std::string>& CruxRequestInfo::mutable_modified_headers() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return modified_headers_;
}

const std::set<std::string>& CruxRequestInfo::removed_headers() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return removed_headers_;
}

std::set<std::string>& CruxRequestInfo::mutable_removed_headers() {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return removed_headers_;
}

const net::HttpResponseHeaders* CruxRequestInfo::original_response_headers()
    const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return original_response_headers_;
}

void CruxRequestInfo::set_original_response_headers(
    const net::HttpResponseHeaders* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  original_response_headers_ = value;
}

scoped_refptr<net::HttpResponseHeaders>*
CruxRequestInfo::override_response_headers() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return override_response_headers_;
}

void CruxRequestInfo::set_override_response_headers(
    scoped_refptr<net::HttpResponseHeaders>* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  override_response_headers_ = value;
}

GURL* CruxRequestInfo::allowed_unsafe_redirect_url() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return allowed_unsafe_redirect_url_;
}

void CruxRequestInfo::set_allowed_unsafe_redirect_url(GURL* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  allowed_unsafe_redirect_url_ = value;
}

CruxNetworkDelegateEventType CruxRequestInfo::event_type() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return event_type_;
}

void CruxRequestInfo::set_event_type(CruxNetworkDelegateEventType value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  event_type_ = value;
}

BlockedBy CruxRequestInfo::blocked_by() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return blocked_by_;
}

void CruxRequestInfo::set_blocked_by(BlockedBy value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  blocked_by_ = value;
}

const std::string& CruxRequestInfo::mock_data_url() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return mock_data_url_;
}

void CruxRequestInfo::set_mock_data_url(const std::string& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  mock_data_url_ = value;
}

bool CruxRequestInfo::ShouldMockRequest() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return blocked_by_ == kAdBlocked && !mock_data_url_.empty();
}

const net::NetworkAnonymizationKey&
CruxRequestInfo::network_anonymization_key() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return network_anonymization_key_;
}

void CruxRequestInfo::set_network_anonymization_key(
    const net::NetworkAnonymizationKey& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  network_anonymization_key_ = value;
}

blink::mojom::ResourceType CruxRequestInfo::resource_type() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return resource_type_;
}

void CruxRequestInfo::set_resource_type(blink::mojom::ResourceType value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  resource_type_ = value;
}

const std::string& CruxRequestInfo::upload_data() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return upload_data_;
}

void CruxRequestInfo::set_upload_data(const std::string& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  upload_data_ = value;
}

const std::optional<std::string>& CruxRequestInfo::devtools_request_id()
    const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return devtools_request_id_;
}

void CruxRequestInfo::set_devtools_request_id(
    const std::optional<std::string>& value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  devtools_request_id_ = value;
}

GURL* CruxRequestInfo::new_url() const {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  return new_url_;
}

void CruxRequestInfo::set_new_url(GURL* value) {
  DCHECK_CALLED_ON_VALID_SEQUENCE(sequence_checker_);
  new_url_ = value;
}

// static
std::unique_ptr<crux::CruxRequestInfo> CruxRequestInfo::MakeCTX(
    const network::ResourceRequest& request,
    content::GlobalRenderFrameHostToken render_frame_token,
    uint64_t request_identifier,
    content::BrowserContext* browser_context,
    crux::CruxRequestInfo* old_ctx,
    base::optional_ref<const url::Origin> original_request_initiator,
    std::optional<content::ContentBrowserClient::URLLoaderFactoryType>
        url_loader_factory_type,
    base::optional_ref<const url::Origin> factory_request_initiator,
    base::optional_ref<const net::IsolationInfo> factory_isolation_info) {
  auto ctx = std::make_unique<crux::CruxRequestInfo>();
  ctx->set_request_identifier(request_identifier);
  ctx->set_method(request.method);
  ctx->set_request_url(request.url);
  const bool use_factory_context =
      url_loader_factory_type &&
      ShouldUseFactoryURLLoaderContext(*url_loader_factory_type);
  std::optional<url::Origin> request_initiator =
      original_request_initiator ? *original_request_initiator
                                 : request.request_initiator;
  if (!request_initiator && use_factory_context && factory_request_initiator) {
    request_initiator = *factory_request_initiator;
  }
  ctx->set_request_initiator(request_initiator);

  ctx->set_referrer(request.referrer);
  ctx->set_referrer_policy(request.referrer_policy);

  ctx->set_resource_type(
      static_cast<blink::mojom::ResourceType>(request.resource_type));

  ctx->set_render_frame_token(render_frame_token);

  // TODO(iefremov): remove tab_url. Change tab_origin from GURL to Origin.
  // ctx->set_tab_url(request.top_frame_origin);
  const net::IsolationInfo* isolation_info = nullptr;
  if (request.trusted_params) {
    isolation_info = &request.trusted_params->isolation_info;
  } else if (use_factory_context && factory_isolation_info) {
    // Worker factories do not have a frame token and their ResourceRequests may
    // not carry TrustedParams. The factory-level IsolationInfo is the only
    // place where the top-frame origin is still available.
    isolation_info = &*factory_isolation_info;
  }
  if (isolation_info) {
    // TODO(iefremov): Turns out it provides us a not expected value for
    // cross-site top-level navigations. Fortunately for now it is not a problem
    // for shields functionality. We should reconsider this machinery, also
    // given that this is always empty for subresources.
    ctx->set_network_anonymization_key(
        isolation_info->network_anonymization_key());
    ctx->set_tab_origin(
        isolation_info->top_frame_origin().value_or(url::Origin()).GetURL());
  }
  // TODO(iefremov): We still need this for WebSockets, currently
  // |AddChannelRequest| provides only old-fashioned |site_for_cookies|.
  // (See |CruxProxyingWebSocket|).
  if (ctx->tab_origin().is_empty()) {
    content::WebContents* contents = content::WebContents::FromRenderFrameHost(
        content::RenderFrameHost::FromFrameToken(ctx->render_frame_token()));
    if (contents) {
      ctx->set_tab_origin(
          url::Origin::Create(contents->GetLastCommittedURL()).GetURL());
    }
  }
  // Shared and service worker WebSockets have no frame, so fall back to the
  // initiator origin for Shields settings.
  if (ctx->tab_origin().is_empty() && ctx->request_initiator()) {
    ctx->set_tab_origin(ctx->request_initiator()->GetURL());
  }

  if (old_ctx) {
    ctx->set_internal_redirect(old_ctx->internal_redirect());
    ctx->set_redirect_source(old_ctx->redirect_source());
  }

  Profile* profile = Profile::FromBrowserContext(browser_context);
  auto* map = HostContentSettingsMapFactory::GetForProfile(profile);
  ctx->set_allow_crux_shields(
      map ? crux_shields::IsCruxShieldsEnabled(map, ctx->tab_origin())
          : true);
  ctx->set_allow_ads(map &&
                     crux_shields::GetAdControlType(map, ctx->tab_origin()) ==
                         crux_shields::ControlType::ALLOW);
  // Currently, "aggressive" mode is registered as a cosmetic filtering control
  // type, even though it can also affect network blocking.
  ctx->set_aggressive_blocking(
      map && crux_shields::GetCosmeticFilteringControlType(
                 map, ctx->tab_origin()) == crux_shields::ControlType::BLOCK);

  // HACK: after we fix multiple creations of CruxRequestInfo we should
  // use only tab_origin. Since we recreate CruxRequestInfo during consequent
  // stages of navigation, |tab_origin| changes and so does |allow_referrers|
  // flag, which is not what we want for determining referrers.
  ctx->set_allow_referrers(map && crux_shields::AreReferrersAllowed(
                                      map, ctx->redirect_source().is_empty()
                                               ? ctx->tab_origin()
                                               : ctx->redirect_source()));
  ctx->set_upload_data(GetUploadData(request));

  ctx->set_browser_context(browser_context);

  // TODO(fmarier): remove this once the hacky code in
  // crux_proxying_url_loader_factory.cc is refactored. See
  // CruxProxyingURLLoaderFactory::InProgressRequest::UpdateRequestInfo().
  if (old_ctx) {
    ctx->set_internal_redirect(old_ctx->internal_redirect());
    ctx->set_redirect_source(old_ctx->redirect_source());
  }

  ctx->set_devtools_request_id(request.devtools_request_id);

  return ctx;
}

}  // namespace crux

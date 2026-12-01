/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_system_request_handler.h"

#include "crux/browser/net/crux_block_safebrowsing_urls.h"
#include "crux/browser/net/crux_common_static_redirect_network_delegate_helper.h"
#include "crux/browser/net/crux_speech_to_text_network_delegate_helper.h"
#include "crux/browser/net/crux_static_redirect_network_delegate_helper.h"
#include "crux/components/constants/crux_services_key.h"
#include "crux/components/constants/crux_services_key_helper.h"
#include "crux/components/constants/network_constants.h"
#include "extensions/common/url_pattern.h"
#include "services/network/public/cpp/resource_request.h"
#include "url/gurl.h"

namespace crux {

std::string CruxServicesKeyForTesting() {
  return BUILDFLAG(CRUX_SERVICES_KEY);
}

void AddCruxServicesKeyHeader(network::ResourceRequest* url_request) {
  if (crux::ShouldAddCruxServicesKeyHeader(url_request->url)) {
    url_request->headers.SetHeaderIfMissing(kCruxServicesKeyHeader,
                                            BUILDFLAG(CRUX_SERVICES_KEY));
  }
  return;
}

network::ResourceRequest OnBeforeSystemRequest(
    const network::ResourceRequest& url_request) {
  GURL new_url;
  crux::OnBeforeURLRequest_BlockSafeBrowsingReportingURLs(url_request.url,
                                                           &new_url);
  crux::OnBeforeURLRequest_StaticRedirectWorkForGURL(url_request.url,
                                                      &new_url);
  crux::OnBeforeURLRequest_CommonStaticRedirectWorkForGURL(url_request.url,
                                                            &new_url);
  network::ResourceRequest patched_request = url_request;
  if (!new_url.is_empty()) {
    patched_request.url = new_url;
  }
  stt::OnBeforeURLRequest_SpoofSpeechToText(&patched_request);
  AddCruxServicesKeyHeader(&patched_request);
  return patched_request;
}

}  // namespace crux

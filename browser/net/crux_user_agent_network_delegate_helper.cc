/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/net/crux_user_agent_network_delegate_helper.h"

#include <memory>
#include <string>

#include "base/strings/string_util.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "net/base/net_errors.h"
#include "net/http/http_request_headers.h"

namespace crux {

namespace {

constexpr char kHeaderSecCHUA[] = "Sec-CH-UA";
constexpr char kHeaderSecCHUAFullVersionList[] = "Sec-CH-UA-Full-Version-List";
constexpr char kCruxBrand[] = "\"Crux\"";
constexpr char kGoogleChromeBrand[] = "\"Google Chrome\"";

bool ReplaceCruxWithGoogleChromeInHeader(net::HttpRequestHeaders* headers,
                                          const char* header_name) {
  std::optional<std::string> header_value = headers->GetHeader(header_name);
  if (header_value) {
    std::string value = header_value.value();
    base::ReplaceFirstSubstringAfterOffset(&value, /*start_offset=*/0,
                                           kCruxBrand, kGoogleChromeBrand);
    headers->SetHeader(header_name, value);
    return true;
  }
  return false;
}

}  // namespace

template <template <typename> class T>
int OnBeforeStartTransaction_UserAgentWork(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    T<CruxRequestInfo> ctx) {
  if (ctx && crux_user_agent::ShouldHideCruxBrand(ctx->tab_origin())) {
    if (ReplaceCruxWithGoogleChromeInHeader(headers, kHeaderSecCHUA)) {
      ctx->mutable_modified_headers().insert(kHeaderSecCHUA);
    }
    if (ReplaceCruxWithGoogleChromeInHeader(headers,
                                             kHeaderSecCHUAFullVersionList)) {
      ctx->mutable_modified_headers().insert(kHeaderSecCHUAFullVersionList);
    }
  }
  return net::OK;
}

template int OnBeforeStartTransaction_UserAgentWork<std::shared_ptr>(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    std::shared_ptr<CruxRequestInfo> ctx);

template int OnBeforeStartTransaction_UserAgentWork<base::WeakPtr>(
    net::HttpRequestHeaders* headers,
    const ResponseCallback& next_callback,
    base::WeakPtr<CruxRequestInfo> ctx);

}  // namespace crux

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_search/browser/crux_search_fallback_host.h"

#include <utility>

#include "base/strings/string_number_conversions.h"
#include "crux/components/crux_search/browser/backup_results_service.h"
#include "net/base/url_util.h"

namespace {
// TODO(https://github.com/brave/brave-browser/issues/48713): This is a case of
// `-Wexit-time-destructors` violation and `[[clang::no_destroy]]` has been
// added in the meantime to fix the build error. Remove this attribute and
// provide a proper fix.
[[clang::no_destroy]] static GURL backup_provider_for_test;
}  // namespace

namespace crux_search {

void CruxSearchFallbackHost::SetBackupProviderForTest(
    const GURL& backup_provider) {
  backup_provider_for_test = backup_provider;
}

CruxSearchFallbackHost::CruxSearchFallbackHost(
    crux_search::BackupResultsService* backup_results_service)
    : backup_results_service_(backup_results_service
                                  ? backup_results_service->GetWeakPtr()
                                  : nullptr),
      weak_factory_(this) {}

CruxSearchFallbackHost::~CruxSearchFallbackHost() = default;

// [static]
GURL CruxSearchFallbackHost::GetBackupResultURL(const GURL& baseURL,
                                                 const std::string& query,
                                                 const std::string& lang,
                                                 const std::string& country,
                                                 const std::string& geo,
                                                 bool filter_explicit_results,
                                                 int page_index) {
  GURL url = baseURL;
  url = net::AppendQueryParameter(url, "q", query);
  if (page_index > 0) {
    url = net::AppendQueryParameter(url, "start",
                                    base::NumberToString(page_index));
  }
  if (!lang.empty()) {
    url = net::AppendQueryParameter(url, "hl", lang);
  }
  if (!country.empty()) {
    url = net::AppendQueryParameter(url, "gl", country);
  }
  if (filter_explicit_results) {
    url = net::AppendQueryParameter(url, "safe", "active");
  }
  return url;
}

void CruxSearchFallbackHost::FetchBackupResults(
    const std::string& query,
    const std::string& lang,
    const std::string& country,
    const std::string& geo,
    bool filter_explicit_results,
    int page_index,
    const std::optional<std::string>& cookie_header_value,
    FetchBackupResultsCallback callback) {
  auto url = GURL("https://www.google.com/search");
  if (!backup_provider_for_test.is_empty()) {
    url = backup_provider_for_test;
  }
  url = GetBackupResultURL(url, query, lang, country, geo,
                           filter_explicit_results, page_index);

  net::HttpRequestHeaders headers;

  headers.SetHeaderIfMissing("x-geo", geo);
  if (cookie_header_value) {
    headers.SetHeader(net::HttpRequestHeaders::kCookie, *cookie_header_value);
  }

  if (!backup_results_service_) {
    OnResultsAvailable(std::move(callback), std::nullopt);
    return;
  }

  backup_results_service_->FetchBackupResults(
      url, headers,
      base::BindOnce(&CruxSearchFallbackHost::OnResultsAvailable,
                     weak_factory_.GetWeakPtr(), std::move(callback)),
      /*low_latency_required=*/true);
}

void CruxSearchFallbackHost::OnResultsAvailable(
    CruxSearchFallbackHost::FetchBackupResultsCallback callback,
    const std::optional<BackupResultsService::BackupResults> backup_results) {
  if (backup_results) {
    std::move(callback).Run(backup_results->html);
    return;
  }
  std::move(callback).Run("");
}

}  // namespace crux_search

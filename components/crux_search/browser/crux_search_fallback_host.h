/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_FALLBACK_HOST_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_FALLBACK_HOST_H_

#include <memory>
#include <optional>
#include <string>

#include "base/memory/weak_ptr.h"
#include "crux/components/crux_search/browser/backup_results_service.h"
#include "crux/components/crux_search/common/crux_search_fallback.mojom.h"
#include "url/gurl.h"

namespace crux_search {

class CruxSearchFallbackHost final
    : public crux_search::mojom::CruxSearchFallback {
 public:
  CruxSearchFallbackHost(const CruxSearchFallbackHost&) = delete;
  CruxSearchFallbackHost& operator=(const CruxSearchFallbackHost&) = delete;
  explicit CruxSearchFallbackHost(
      crux_search::BackupResultsService* backup_results_service);
  ~CruxSearchFallbackHost() override;

  void FetchBackupResults(const std::string& query_string,
                          const std::string& lang,
                          const std::string& country,
                          const std::string& geo,
                          bool filter_explicit_results,
                          int page_index,
                          const std::optional<std::string>& cookie_header_value,
                          FetchBackupResultsCallback callback) override;

  static GURL GetBackupResultURL(const GURL& baseURL,
                                 const std::string& query,
                                 const std::string& lang,
                                 const std::string& country,
                                 const std::string& geo,
                                 bool filter_explicit_results,
                                 int page_index);
  static void SetBackupProviderForTest(const GURL&);

 private:
  void OnResultsAvailable(
      CruxSearchFallbackHost::FetchBackupResultsCallback callback,
      const std::optional<BackupResultsService::BackupResults> backup_results);
  base::WeakPtr<BackupResultsService> backup_results_service_;
  base::WeakPtrFactory<CruxSearchFallbackHost> weak_factory_;
};

}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_FALLBACK_HOST_H_

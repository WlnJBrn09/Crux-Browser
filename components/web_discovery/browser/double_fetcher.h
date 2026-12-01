/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_WEB_DISCOVERY_BROWSER_DOUBLE_FETCHER_H_
#define CRUX_COMPONENTS_WEB_DISCOVERY_BROWSER_DOUBLE_FETCHER_H_

#include <memory>
#include <optional>
#include <string>

#include "base/memory/raw_ptr.h"
#include "base/values.h"
#include "crux/components/crux_search/browser/backup_results_service.h"
#include "crux/components/web_discovery/browser/request_queue.h"
#include "url/gurl.h"

class PrefService;

namespace network {
class SharedURLLoaderFactory;
class SimpleURLLoader;
}  // namespace network

namespace web_discovery {

// Makes anonymous requests to relevant page URLs, without involvement of the
// user's session. In the case of search engine result pages, the result of the
// double fetch will scraped for search engine results for a future submission.
// Uses `RequestQueue` to persist and schedule double fetches. Requests
// will be sent on somewhat random intervals averaging to a minute.
class DoubleFetcher {
 public:
  using FetchedCallback =
      base::RepeatingCallback<void(const GURL& url,
                                   const base::Value& associated_data,
                                   std::optional<std::string> response_body)>;
  DoubleFetcher(PrefService* profile_prefs,
                network::SharedURLLoaderFactory* shared_url_loader_factory,
                crux_search::BackupResultsService* backup_results_service,
                FetchedCallback callback);
  ~DoubleFetcher();

  DoubleFetcher(const DoubleFetcher&) = delete;
  DoubleFetcher& operator=(const DoubleFetcher&) = delete;

  // Queues a double fetch for a given URL. The associated data will be stored
  // beside the queue request, and will be passed to the `FetchedCallback`
  // upon completion.
  void ScheduleDoubleFetch(const GURL& url, base::Value associated_data);

 private:
  void OnFetchTimer(const base::Value& request_data);
  void OnURLLoaderResponse(const GURL& url,
                           std::optional<std::string> response_body);
  void OnRenderedResponse(
      const GURL& url,
      std::optional<crux_search::BackupResultsService::BackupResults> results);
  void OnRequestComplete(const GURL& url,
                         std::optional<int> response_code,
                         std::optional<std::string> response_body);

  raw_ptr<PrefService> profile_prefs_;
  raw_ptr<network::SharedURLLoaderFactory> shared_url_loader_factory_;
  std::unique_ptr<network::SimpleURLLoader> url_loader_;
  raw_ptr<crux_search::BackupResultsService> backup_results_service_;

  RequestQueue request_queue_;

  FetchedCallback callback_;

  base::WeakPtrFactory<DoubleFetcher> weak_ptr_factory_{this};
};

}  // namespace web_discovery

#endif  // CRUX_COMPONENTS_WEB_DISCOVERY_BROWSER_DOUBLE_FETCHER_H_

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_EXCEPTIONS_H_
#define CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_EXCEPTIONS_H_

#include <set>
#include <string>
#include <string_view>

#include "base/files/file_path.h"
#include "base/gtest_prod_util.h"
#include "base/memory/singleton.h"
#include "base/memory/weak_ptr.h"
#include "url/gurl.h"

namespace component_updater {
class ComponentUpdateService;
}  // namespace component_updater

namespace crux_user_agent {

class CruxUserAgentExceptions {
 public:
  CruxUserAgentExceptions(const CruxUserAgentExceptions&) = delete;
  CruxUserAgentExceptions& operator=(const CruxUserAgentExceptions&) = delete;
  ~CruxUserAgentExceptions();
  static CruxUserAgentExceptions* GetInstance();  // singleton

  void OnComponentReady(const base::FilePath&);
  bool CanShowCrux(const GURL& url);
  void SetIsReadyForTesting() { is_ready_ = true; }
  void AddToExceptedDomainsForTesting(std::string_view domain);

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxUserAgentExceptionsUnitTest,
                           TestCanShowCruxDomainsLoaded);
  CruxUserAgentExceptions();
  void OnExceptedDomainsLoaded(const std::string& contents);

  base::FilePath component_path_;
  std::set<std::string> excepted_domains_;
  bool is_ready_ = false;
  raw_ptr<component_updater::ComponentUpdateService> component_update_service_;
  base::WeakPtrFactory<CruxUserAgentExceptions> weak_factory_{this};

  friend struct base::DefaultSingletonTraits<CruxUserAgentExceptions>;
  friend class CruxUserAgentExceptionsUnitTest;
};

// Returns true when `url` is excepted and should therefore report
// "Google Chrome" rather than "Crux". Returns false when the feature is
// disabled or the exceptions list has not loaded yet.
bool ShouldHideCruxBrand(const GURL& url);

}  // namespace crux_user_agent

#endif  // CRUX_COMPONENTS_CRUX_USER_AGENT_BROWSER_CRUX_USER_AGENT_EXCEPTIONS_H_

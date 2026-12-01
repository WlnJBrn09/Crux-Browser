/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"

#include <set>
#include <string>
#include <vector>

#include "base/feature_list.h"
#include "base/files/file_path.h"
#include "base/strings/string_split.h"
#include "base/task/thread_pool.h"
#include "crux/components/crux_component_updater/browser/dat_file_util.h"
#include "crux/components/crux_user_agent/common/features.h"
#include "net/base/registry_controlled_domains/registry_controlled_domain.h"

constexpr char kCruxUserAgentExceptionsFile[] = "crux-checks.txt";

namespace crux_user_agent {

// static
CruxUserAgentExceptions* CruxUserAgentExceptions::GetInstance() {
  // Check if feature flag is enabled.
  if (!base::FeatureList::IsEnabled(
          crux_user_agent::features::kUseCruxUserAgent)) {
    return nullptr;
  }
  return base::Singleton<CruxUserAgentExceptions>::get();
}

CruxUserAgentExceptions::CruxUserAgentExceptions() = default;

CruxUserAgentExceptions::~CruxUserAgentExceptions() {
  excepted_domains_.clear();
}

void CruxUserAgentExceptions::OnExceptedDomainsLoaded(
    const std::string& contents) {
  if (contents.empty()) {
    // We don't have the file yet.
    return;
  }
  std::vector<std::string> lines = base::SplitString(
      contents, "\n", base::TRIM_WHITESPACE, base::SPLIT_WANT_NONEMPTY);
  excepted_domains_.insert(lines.begin(), lines.end());
  is_ready_ = true;
  return;
}

void CruxUserAgentExceptions::OnComponentReady(const base::FilePath& path) {
  component_path_ = path;

  base::ThreadPool::PostTaskAndReplyWithResult(
      FROM_HERE, {base::MayBlock()},
      base::BindOnce(
          &crux_component_updater::GetDATFileAsString,
          component_path_.AppendASCII(kCruxUserAgentExceptionsFile)),
      base::BindOnce(&CruxUserAgentExceptions::OnExceptedDomainsLoaded,
                     weak_factory_.GetWeakPtr()));
}

bool CruxUserAgentExceptions::CanShowCrux(const GURL& url) {
  if (!is_ready_) {
    // We don't have the exceptions list loaded yet. To avoid breakage,
    // show Crux for any website.
    return true;
  }

  std::string domain = net::registry_controlled_domains::GetDomainAndRegistry(
      url, net::registry_controlled_domains::INCLUDE_PRIVATE_REGISTRIES);

  // Show Crux only if the domain is not on the exceptions list.
  return !excepted_domains_.contains(domain);
}

void CruxUserAgentExceptions::AddToExceptedDomainsForTesting(
    std::string_view domain) {
  excepted_domains_.insert(std::string(domain));
}

bool ShouldHideCruxBrand(const GURL& url) {
  auto* exceptions = CruxUserAgentExceptions::GetInstance();
  return exceptions && !exceptions->CanShowCrux(url);
}

}  // namespace crux_user_agent

// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_search/common/crux_search_default.mojom.h"

class TemplateURLService;
class TemplateURL;
class PrefService;
class PrefRegistrySimple;

namespace crux_search {

class CruxSearchDefaultHost final
    : public crux_search::mojom::CruxSearchDefault {
 public:
  static void RegisterProfilePrefs(PrefRegistrySimple* registry);

  CruxSearchDefaultHost(const CruxSearchDefaultHost&) = delete;
  CruxSearchDefaultHost& operator=(const CruxSearchDefaultHost&) = delete;

  CruxSearchDefaultHost(std::string_view host,
                         TemplateURLService* template_url_service,
                         PrefService* prefs);
  ~CruxSearchDefaultHost() override;

  // crux_search::mojom::CruxSearchDefault:
  void SetCanAlwaysSetDefault() override;
  void GetCanSetDefaultSearchProvider(
      GetCanSetDefaultSearchProviderCallback callback) override;
  void SetIsDefaultSearchProvider() override;

 private:
  bool CanSetDefaultSearchProvider(TemplateURL* provider, bool is_historic);
  uint64_t GetMaxDailyCanAskCount();
  uint64_t GetMaxTotalCanAskCount();

  bool can_always_set_default_ = false;
  bool can_set_default_ = false;
  const std::string host_;
  raw_ptr<TemplateURLService> template_url_service_ = nullptr;
  raw_ptr<PrefService> prefs_ = nullptr;
};

}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_H_

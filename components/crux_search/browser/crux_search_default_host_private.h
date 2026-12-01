// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_PRIVATE_H_
#define CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_PRIVATE_H_

#include "crux/components/crux_search/common/crux_search_default.mojom.h"

class TemplateURLService;
class PrefService;

namespace crux_search {

class CruxSearchDefaultHostPrivate final
    : public crux_search::mojom::CruxSearchDefault {
 public:
  CruxSearchDefaultHostPrivate(const CruxSearchDefaultHostPrivate&) = delete;
  CruxSearchDefaultHostPrivate& operator=(
      const CruxSearchDefaultHostPrivate&) = delete;

  CruxSearchDefaultHostPrivate() = default;
  ~CruxSearchDefaultHostPrivate() override;

  // crux_search::mojom::CruxSearchDefault:
  void SetCanAlwaysSetDefault() override;
  void GetCanSetDefaultSearchProvider(
      GetCanSetDefaultSearchProviderCallback callback) override;
  void SetIsDefaultSearchProvider() override;
};

}  // namespace crux_search

#endif  // CRUX_COMPONENTS_CRUX_SEARCH_BROWSER_CRUX_SEARCH_DEFAULT_HOST_PRIVATE_H_

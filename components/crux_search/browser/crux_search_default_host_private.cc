// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/components/crux_search/browser/crux_search_default_host_private.h"

#include <utility>

namespace crux_search {

CruxSearchDefaultHostPrivate::~CruxSearchDefaultHostPrivate() = default;

void CruxSearchDefaultHostPrivate::SetCanAlwaysSetDefault() {}

void CruxSearchDefaultHostPrivate::GetCanSetDefaultSearchProvider(
    GetCanSetDefaultSearchProviderCallback callback) {
  std::move(callback).Run(false);
}

void CruxSearchDefaultHostPrivate::SetIsDefaultSearchProvider() {}

}  // namespace crux_search

/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_HOST_HOSTS_ANONYMOUS_SEARCH_URL_HOST_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_HOST_HOSTS_ANONYMOUS_SEARCH_URL_HOST_H_

#include <string>

#include "crux/components/crux_ads/core/internal/common/url/request_builder/host/hosts/url_host_interface.h"

namespace crux_ads {

class AnonymousSearchUrlHost final : public UrlHostInterface {
 public:
  // UrlHostInterface:
  std::string Get() const override;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_HOST_HOSTS_ANONYMOUS_SEARCH_URL_HOST_H_

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_URL_REQUEST_BUILDER_INTERFACE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_URL_REQUEST_BUILDER_INTERFACE_H_

#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

class UrlRequestBuilderInterface {
 public:
  virtual mojom::UrlRequestInfoPtr Build() = 0;

 protected:
  virtual ~UrlRequestBuilderInterface() = default;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_COMMON_URL_REQUEST_BUILDER_URL_REQUEST_BUILDER_INTERFACE_H_

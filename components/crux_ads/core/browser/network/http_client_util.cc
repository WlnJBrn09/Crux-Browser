/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_ads/core/browser/network/http_client_util.h"

#include "crux/components/crux_ads/core/browser/network/oblivious_http_constants.h"
#include "net/traffic_annotation/network_traffic_annotation.h"
#include "url/gurl.h"

namespace crux_ads {

GURL ObliviousHttpKeyConfigUrl(bool use_staging) {
  return GURL(use_staging ? kStagingObliviousHttpKeyConfigUrl
                          : kProductionObliviousHttpKeyConfigUrl);
}

GURL ObliviousHttpRelayUrl(bool use_staging) {
  return GURL(use_staging ? kStagingObliviousHttpRelayUrl
                          : kProductionObliviousHttpRelayUrl);
}

net::NetworkTrafficAnnotationTag GetNetworkTrafficAnnotationTag() {
  return net::DefineNetworkTrafficAnnotation("crux_ads", R"(
      semantics {
        sender: "Crux Ads"
        description:
          "This service is used to communicate with Crux servers "
          "to send and retrieve information for Ads."
        trigger:
          "Triggered by user viewing ads or at various intervals."
        data:
          "Ads catalog and Confirmations."
        destination: WEBSITE
      }
      policy {
        cookies_allowed: NO
        setting:
          "You can enable or disable this feature by visiting crux://rewards."
        policy_exception_justification:
          "Not implemented."
      }
    )");
}

}  // namespace crux_ads

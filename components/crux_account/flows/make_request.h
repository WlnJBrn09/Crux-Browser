/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_FLOWS_MAKE_REQUEST_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_FLOWS_MAKE_REQUEST_H_

#include "net/traffic_annotation/network_traffic_annotation.h"

namespace crux_account::internal {

inline constexpr net::NetworkTrafficAnnotationTag kTrafficAnnotation =
    net::DefineNetworkTrafficAnnotation("crux_account_endpoints",
                                        R"(
  semantics {
    sender: "Crux Account client"
    description:
      "Implements the creation or sign-in process for a Crux Account."
    trigger:
      "User attempts to create or sign in to a Crux Account from settings."
    user_data: {
      type: EMAIL
    }
    data:
      "Blinded cryptographic message for secure password setup "
      "and account email address."
      "Verification token for account activation and "
      "serialized cryptographic record for account finalization."
    destination: OTHER
    destination_other: "Crux Account service"
  }
  policy {
    cookies_allowed: NO
    policy_exception_justification:
      "These requests are essential for Crux Account creation and sign-in "
      "and cannot be disabled by policy."
  }
)");

template <typename Request>
auto MakeRequest() {
  Request request;
  request.network_traffic_annotation_tag =
      net::MutableNetworkTrafficAnnotationTag(kTrafficAnnotation);
  return request;
}

}  // namespace crux_account::internal

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_FLOWS_MAKE_REQUEST_H_

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_NET_BASE_FEATURES_H_
#define CRUX_CHROMIUM_SRC_NET_BASE_FEATURES_H_

#include "base/feature_list.h"
#include "base/metrics/field_trial_params.h"
#include "crux/net/dns/secure_dns_endpoints.h"
#include "net/base/net_export.h"

namespace net {
namespace features {

NET_EXPORT BASE_DECLARE_FEATURE(kCruxEphemeralStorageKeepAlive);
NET_EXPORT extern const base::FeatureParam<int>
    kCruxEphemeralStorageKeepAliveTimeInSeconds;
NET_EXPORT BASE_DECLARE_FEATURE(kCruxFirstPartyEphemeralStorage);
NET_EXPORT BASE_DECLARE_FEATURE(kCruxHttpsByDefault);
NET_EXPORT BASE_DECLARE_FEATURE(kCruxFallbackDoHProvider);
NET_EXPORT extern const base::FeatureParam<DohFallbackEndpointType>
    kCruxFallbackDoHProviderEndpoint;
NET_EXPORT BASE_DECLARE_FEATURE(kCruxPartitionHSTS);
NET_EXPORT BASE_DECLARE_FEATURE(kCruxTorWindowsHttpsOnly);
NET_EXPORT BASE_DECLARE_FEATURE(kCruxForgetFirstPartyStorage);
NET_EXPORT BASE_DECLARE_FEATURE(kCruxProvisionalTLDEphemeralLifetime);
NET_EXPORT extern const base::FeatureParam<int>
    kCruxForgetFirstPartyStorageStartupCleanupDelayInSeconds;
NET_EXPORT extern const base::FeatureParam<bool>
    kCruxForgetFirstPartyStorageByDefault;

}  // namespace features
}  // namespace net

#include <net/base/features.h>  // IWYU pragma: export

#endif  // CRUX_CHROMIUM_SRC_NET_BASE_FEATURES_H_

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/net/dns/secure_dns_endpoints.h"

#include <net/base/features.cc>

namespace net::features {

BASE_FEATURE(kCruxEphemeralStorageKeepAlive,
             base::FEATURE_ENABLED_BY_DEFAULT);

const base::FeatureParam<int> kCruxEphemeralStorageKeepAliveTimeInSeconds = {
    &kCruxEphemeralStorageKeepAlive,
    "CruxEphemeralStorageKeepAliveTimeInSeconds", 30};

BASE_FEATURE(kCruxFirstPartyEphemeralStorage,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Partition HSTS state storage by top frame site.
BASE_FEATURE(kCruxPartitionHSTS,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Enables HTTPS-Only Mode in Private Windows with Tor by default.
BASE_FEATURE(kCruxTorWindowsHttpsOnly,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Enabled HTTPS by Default.
BASE_FEATURE(kCruxHttpsByDefault,
             "HttpsByDefault",
             base::FEATURE_ENABLED_BY_DEFAULT);

// When enabled, use a fallback DNS over HTTPS (DoH)
// provider when the current DNS provider does not offer Secure DNS.
BASE_FEATURE(kCruxFallbackDoHProvider,
             base::FEATURE_DISABLED_BY_DEFAULT);

constexpr base::FeatureParam<DohFallbackEndpointType>::Option
    kCruxFallbackDoHProviderEndpointOptions[] = {
        {DohFallbackEndpointType::kNone, "none"},
        {DohFallbackEndpointType::kQuad9, "quad9"},
        {DohFallbackEndpointType::kWikimedia, "wikimedia"},
        {DohFallbackEndpointType::kCloudflare, "cloudflare"}};
constexpr base::FeatureParam<DohFallbackEndpointType>
    kCruxFallbackDoHProviderEndpoint{
        &kCruxFallbackDoHProvider, "CruxFallbackDoHProviderEndpoint",
        DohFallbackEndpointType::kNone,
        &kCruxFallbackDoHProviderEndpointOptions};

// Add "Forget by default" cookie blocking mode which cleanups storage after a
// website is closed.
BASE_FEATURE(kCruxForgetFirstPartyStorage,
             base::FEATURE_ENABLED_BY_DEFAULT);

// Ephemeralize third party cookies set during redirects.
BASE_FEATURE(kCruxProvisionalTLDEphemeralLifetime,
             base::FEATURE_ENABLED_BY_DEFAULT);

const base::FeatureParam<int>
    kCruxForgetFirstPartyStorageStartupCleanupDelayInSeconds = {
        &kCruxForgetFirstPartyStorage,
        "CruxForgetFirstPartyStorageStartupCleanupDelayInSeconds", 5};

const base::FeatureParam<bool> kCruxForgetFirstPartyStorageByDefault = {
    &kCruxForgetFirstPartyStorage, "CruxForgetFirstPartyStorageByDefault",
    false};

}  // namespace net::features

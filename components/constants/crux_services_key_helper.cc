/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/constants/crux_services_key_helper.h"

#include "base/strings/pattern.h"
#include "url/gurl.h"
#include "url/url_constants.h"

namespace crux {

inline constexpr char kCruxProxyPattern[] = "*.brave.com";
inline constexpr char kCruxSoftwareProxyPattern[] = "*.bravesoftware.com";

bool ShouldAddCruxServicesKeyHeader(const GURL& url) {
  return url.SchemeIs(url::kHttpsScheme) &&
         (base::MatchPattern(url.host(), kCruxProxyPattern) ||
          base::MatchPattern(url.host(), kCruxSoftwareProxyPattern));
}

}  // namespace crux

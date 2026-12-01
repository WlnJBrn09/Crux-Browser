/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_account/crux_account_navigation_throttle.h"

#include "base/check.h"
#include "base/memory/ptr_util.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/constants/webui_url_constants.h"
#include "content/public/browser/navigation_handle.h"
#include "content/public/browser/navigation_throttle_registry.h"
#include "content/public/common/url_constants.h"
#include "net/base/net_errors.h"
#include "ui/base/page_transition_types.h"
#include "url/gurl.h"

// static
void CruxAccountNavigationThrottle::MaybeCreateAndAdd(
    content::NavigationThrottleRegistry& registry) {
  if (!crux_account::features::IsCruxAccountEnabled()) {
    return;
  }

  // Match every path under the host, not just "/".
  // On Android/iOS, the WebUI also serves the Settings rows at "/settings".
  if (const GURL& url = registry.GetNavigationHandle().GetURL();
      !url.SchemeIs(content::kChromeUIScheme) ||
      url.host() != kCruxAccountHost) {
    return;
  }

  registry.AddThrottle(
      base::WrapUnique(new CruxAccountNavigationThrottle(registry)));
}

CruxAccountNavigationThrottle::~CruxAccountNavigationThrottle() = default;

CruxAccountNavigationThrottle::CruxAccountNavigationThrottle(
    content::NavigationThrottleRegistry& registry)
    : content::NavigationThrottle(registry) {
  CHECK(crux_account::features::IsCruxAccountEnabled());
}

content::NavigationThrottle::ThrottleCheckResult
CruxAccountNavigationThrottle::WillStartRequest() {
  return ui::PageTransitionCoreTypeIs(navigation_handle()->GetPageTransition(),
                                      ui::PAGE_TRANSITION_AUTO_TOPLEVEL)
             ? PROCEED
             : ThrottleCheckResult{CANCEL, net::ERR_INVALID_URL};
}

const char* CruxAccountNavigationThrottle::GetNameForLogging() {
  return "CruxAccountNavigationThrottle";
}

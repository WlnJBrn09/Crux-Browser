/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_NAVIGATION_THROTTLE_H_
#define CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_NAVIGATION_THROTTLE_H_

#include "content/public/browser/navigation_throttle.h"

namespace content {
class NavigationThrottleRegistry;
}  // namespace content

class CruxAccountNavigationThrottle : public content::NavigationThrottle {
 public:
  static void MaybeCreateAndAdd(content::NavigationThrottleRegistry& registry);

  CruxAccountNavigationThrottle(const CruxAccountNavigationThrottle&) =
      delete;
  CruxAccountNavigationThrottle& operator=(
      const CruxAccountNavigationThrottle&) = delete;

  ~CruxAccountNavigationThrottle() override;

 private:
  explicit CruxAccountNavigationThrottle(
      content::NavigationThrottleRegistry& registry);

  // content::NavigationThrottle:
  content::NavigationThrottle::ThrottleCheckResult WillStartRequest() override;
  const char* GetNameForLogging() override;
};

#endif  // CRUX_BROWSER_CRUX_ACCOUNT_CRUX_ACCOUNT_NAVIGATION_THROTTLE_H_

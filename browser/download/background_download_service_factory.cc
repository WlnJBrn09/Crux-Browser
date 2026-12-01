/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_browser_process.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"

namespace crux_shields {

AdBlockSubscriptionServiceManager* GetAdBlockSubscriptionServiceManager() {
  return g_crux_browser_process->ad_block_service()
      ->subscription_service_manager();
}

}  // namespace crux_shields

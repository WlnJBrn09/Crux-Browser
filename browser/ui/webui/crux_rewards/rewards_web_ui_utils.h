/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_WEB_UI_UTILS_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_WEB_UI_UTILS_H_

#include "crux/components/crux_rewards/core/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

namespace content {
class BrowserContext;
}

class GURL;

namespace crux_rewards {

bool ShouldBlockRewardsWebUI(content::BrowserContext* browser_context,
                             const GURL& url);

}  // namespace crux_rewards

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_WEB_UI_UTILS_H_

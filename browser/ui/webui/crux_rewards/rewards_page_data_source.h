/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_DATA_SOURCE_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_DATA_SOURCE_H_

#include <string>

#include "crux/components/crux_rewards/core/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

namespace content {
class WebUI;
}

namespace crux_rewards {

// Creates a WebUIDataSource for the Rewards page and adds it to the browser
// context.
void CreateAndAddRewardsPageDataSource(content::WebUI& web_ui,
                                       std::string_view host);

}  // namespace crux_rewards

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_REWARDS_REWARDS_PAGE_DATA_SOURCE_H_

/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/ai_chat/core/common/utils.h"

#include <string_view>

#include "crux/crux_domains/service_domains.h"
#include "crux/components/ai_chat/core/common/constants.h"
#include "url/gurl.h"
#include "url/url_constants.h"

namespace ai_chat {

bool IsCruxSearchURL(const GURL& url) {
  return url.is_valid() && url.SchemeIs(url::kHttpsScheme) &&
         url.host() == crux_domains::GetServicesDomain(kCruxSearchURLPrefix);
}

bool IsOpenAIChatButtonFromCruxSearchURL(const GURL& url) {
  // Use search.brave.com in all cases because href on search site is
  // hardcoded to search.brave.com for all environments.
  return url.is_valid() && url.SchemeIs(url::kHttpsScheme) &&
         url.host() == "search.brave.com" && url.path() == "/leo" &&
         !url.ref().empty();
}

}  // namespace ai_chat

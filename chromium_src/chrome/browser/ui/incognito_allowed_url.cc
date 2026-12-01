// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/browser/ui/incognito_allowed_url.h"

#include <string>
#include <string_view>

#include "crux/components/crux_recap/common/webui_constants.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/common/webui_url_constants.h"
#include "content/public/common/url_constants.h"
#include "url/gurl.h"

namespace {

bool IsURLAllowedInIncognitoCruxImpl(const GURL& url) {
  if (url.scheme() != content::kChromeUIScheme) {
    return true;
  }

  std::string_view host = url.host();
  if (host == kRewardsPageHost || host == chrome::kChromeUISyncInternalsHost ||
      host == chrome::kCruxUISyncHost || host == kAdblockHost ||
      host == kWelcomeHost || host == kCruxGettingStartedHost ||
      host == kCruxRecapHost) {
    return false;
  }

  return true;
}

}  // namespace

#define CRUX_IS_URL_ALLOWED_IN_INCOGNITO     \
  if (!IsURLAllowedInIncognitoCruxImpl(url)) \
    return false;

#include <chrome/browser/ui/incognito_allowed_url.cc>

#undef CRUX_IS_URL_ALLOWED_IN_INCOGNITO

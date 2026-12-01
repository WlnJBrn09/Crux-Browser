/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_vpn/vpn_utils.h"

#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "components/prefs/pref_service.h"
#include "components/user_prefs/user_prefs.h"

namespace crux_vpn {

bool IsAllowedForContext(content::BrowserContext* context) {
  return Profile::FromBrowserContext(context)->IsRegularProfile() &&
         crux_vpn::IsCruxVPNFeatureEnabled();
}

bool IsCruxVPNEnabled(content::BrowserContext* context) {
  // TODO(simonhong): Can we use this check for android?
  // For now, vpn is disabled by default on desktop but not sure on
  // android.
#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC)
  return crux_vpn::IsCruxVPNEnabled(user_prefs::UserPrefs::Get(context)) &&
         IsAllowedForContext(context);
#else
  return Profile::FromBrowserContext(context)->IsRegularProfile();
#endif
}

}  // namespace crux_vpn

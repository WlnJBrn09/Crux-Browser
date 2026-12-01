/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/ntp_background_images/browser/sponsored_content/new_tab_takeover/new_tab_takeover_disclosure_tooltip_util.h"

#include "base/check_op.h"
#include "crux/components/crux_rewards/core/pref_names.h"
#include "crux/components/ntp_background_images/common/pref_names.h"
#include "components/prefs/pref_service.h"

namespace ntp_background_images {

bool ShouldAutoDisplayNewTabTakeoverDisclosureTooltip(
    const PrefService& prefs) {
  if (prefs.GetBoolean(crux_rewards::prefs::kEnabled)) {
    return false;
  }

  return prefs.GetInteger(prefs::kNewTabTakeoverInfobarRemainingDisplayCount) >
         0;
}

void RecordNewTabTakeoverDisclosureTooltipWasDisplayed(PrefService& prefs) {
  const int count =
      prefs.GetInteger(prefs::kNewTabTakeoverInfobarRemainingDisplayCount);
  CHECK_GT(count, 0);
  prefs.SetInteger(prefs::kNewTabTakeoverInfobarRemainingDisplayCount,
                   count - 1);
}

void SuppressNewTabTakeoverDisclosureTooltip(PrefService& prefs) {
  prefs.SetInteger(prefs::kNewTabTakeoverInfobarRemainingDisplayCount, 0);
}

}  // namespace ntp_background_images

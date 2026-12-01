/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_BROWSER_REMINDER_REMINDER_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_BROWSER_REMINDER_REMINDER_UTIL_H_

#include "crux/components/crux_ads/browser/reminder/reminder_info.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

ReminderInfo CreateReminder(mojom::ReminderType mojom_reminder_type);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_BROWSER_REMINDER_REMINDER_UTIL_H_

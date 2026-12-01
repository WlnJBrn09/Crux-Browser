/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_PREFS_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_PREFS_UTIL_H_

class PrefService;

namespace crux_adaptive_captcha {

void MigrateObsoleteProfilePrefs(PrefService* prefs);

}  // namespace crux_adaptive_captcha

#endif  // CRUX_COMPONENTS_CRUX_ADAPTIVE_CAPTCHA_PREFS_UTIL_H_

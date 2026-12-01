/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_DE_AMP_COMMON_PREF_NAMES_H_
#define CRUX_COMPONENTS_DE_AMP_COMMON_PREF_NAMES_H_

class PrefRegistrySimple;

namespace de_amp {

// Is De-AMP feature currently enabled
inline constexpr char kDeAmpPrefEnabled[] = "crux.de_amp.enabled";

void RegisterProfilePrefs(PrefRegistrySimple* registry);

}  // namespace de_amp

#endif  // CRUX_COMPONENTS_DE_AMP_COMMON_PREF_NAMES_H_

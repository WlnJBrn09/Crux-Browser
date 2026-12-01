/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_TALK_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_TALK_PREF_NAMES_H_

#include "crux/components/crux_talk/buildflags/buildflags.h"

// Ensure this header is only included when Crux Talk is enabled
static_assert(BUILDFLAG(ENABLE_CRUX_TALK),
              "crux_talk/pref_names.h should not be included when "
              "ENABLE_CRUX_TALK is false");

namespace crux_talk {
namespace prefs {

inline constexpr char kNewTabPageShowCruxTalk[] =
    "crux.new_tab_page.show_together";

inline constexpr char kDisabledByPolicy[] = "crux.talk.disabled_by_policy";
}  // namespace prefs
}  // namespace crux_talk

#endif  // CRUX_COMPONENTS_CRUX_TALK_PREF_NAMES_H_

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_OMNIBOX_CLEAN_LINK_UTILS_H_
#define CRUX_BROWSER_UI_OMNIBOX_CLEAN_LINK_UTILS_H_

#include <optional>

#include "url/gurl.h"

class OmniboxEditModel;
class OmniboxView;

namespace crux {

// Returns the URL that "Copy Clean Link" would clean and copy from the
// omnibox's selected text, or nullopt when the selection does not copy as a
// URL.
std::optional<GURL> GetSelectedURLForCleanLink(const OmniboxView& omnibox_view,
                                               OmniboxEditModel& edit_model);

}  // namespace crux

#endif  // CRUX_BROWSER_UI_OMNIBOX_CLEAN_LINK_UTILS_H_

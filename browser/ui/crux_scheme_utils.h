// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_CRUX_SCHEME_UTILS_H_
#define CRUX_BROWSER_UI_CRUX_SCHEME_UTILS_H_

#include <string>

namespace crux_utils {
// Replaces the chrome:// scheme with crux:// scheme in the given |url_string|.
bool ReplaceChromeToCruxScheme(std::u16string& url_string);
}  // namespace crux_utils

#endif  // CRUX_BROWSER_UI_CRUX_SCHEME_UTILS_H_

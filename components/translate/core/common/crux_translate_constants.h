/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_TRANSLATE_CORE_COMMON_CRUX_TRANSLATE_CONSTANTS_H_
#define CRUX_COMPONENTS_TRANSLATE_CORE_COMMON_CRUX_TRANSLATE_CONSTANTS_H_

namespace translate {

inline constexpr char kCruxTranslateOrigin[] = "https://translate.brave.com";
inline constexpr char kCruxTranslateScriptURL[] =
    "https://translate.brave.com/static/v1/element.js";

// The used version of translate static resources (js/css files).
// Used in crux_translate.js as a replacement to /translate_static/ part in
// original script URLs.
inline constexpr char kCruxTranslateStaticPath[] = "/static/v1/";

}  // namespace translate

#endif  // CRUX_COMPONENTS_TRANSLATE_CORE_COMMON_CRUX_TRANSLATE_CONSTANTS_H_

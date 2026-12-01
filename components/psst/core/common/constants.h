// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_PSST_CORE_COMMON_CONSTANTS_H_
#define CRUX_COMPONENTS_PSST_CORE_COMMON_CONSTANTS_H_

namespace psst {

inline constexpr char kCruxPsst[] = "cruxPsst";

inline constexpr char kCruxPsstHost[] = "psst";
inline constexpr char kCruxUIPsstURL[] = "chrome://psst/";

// Only reachable from the PSST isolated world native object, used for
// collecting PSST scripts logs
inline constexpr char kPsstNativeObjectName[] = "__cruxPsstNative";

inline constexpr char16_t kPsstReportDialogLearnMoreUrl[] =
    u"https://support.brave.app/hc/en-us/articles/47405731650957";

}  // namespace psst

#endif  // CRUX_COMPONENTS_PSST_CORE_COMMON_CONSTANTS_H_

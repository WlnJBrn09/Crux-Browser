/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "components/embedder_support/user_agent_utils.h"

#include "base/strings/strcat.h"
#include "base/system/sys_info.h"

namespace {

constexpr char kCruxBrandNameForCHUA[] = "Crux";

}  // namespace

namespace embedder_support {
std::string BuildModelInfo_ChromiumImpl();

std::string BuildModelInfo() {
  return std::string();
}
}  // namespace embedder_support

// Chromium uses `version_info::GetProductName()` to get the browser's "brand"
// name, but on MacOS we use different names for different channels (adding Beta
// or Nightly, for example). In the UA client hint, though, we want a consistent
// name regardless of the channel, so we just hard-code it. Note, that we use
// IDS_PRODUCT_NAME from app/chromium_strings.grd (crux_strings.grd) in
// constructing the UA in crux/browser/crux_content_browser_client.cc, but we
// can't use it here in the //components.
#define CRUX_GET_USER_AGENT_BRAND_LIST brand = kCruxBrandNameForCHUA;

#define CRUX_BRAND_VERSION_OVERRIDE_FOR_FULL_BRAND_VERSION_TYPE \
  base::StrCat({major_version, ".0.0.0"})

#define CRUX_GET_ANDROID_OS_INFO \
  include_android_model = IncludeAndroidModel::Exclude;

// In the translation unit `BuildModelInfo` occurrences are translated to
// `BuildModelInfo_ChromiumImpl`, which cancels out the empty string override.
// This particular override enforces that definition.
#define HardwareModelName() HardwareModelName() == "" ? "" : ""

#define BuildModelInfo BuildModelInfo_ChromiumImpl

#include <components/embedder_support/user_agent_utils.cc>
#undef CRUX_BRAND_VERSION_OVERRIDE_FOR_FULL_BRAND_VERSION_TYPE
#undef CRUX_GET_USER_AGENT_BRAND_LIST
#undef BuildModelInfo
#undef CRUX_GET_ANDROID_OS_INFO
#undef HardwareModelName

// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_WEBUI_WEBUI_RESOURCES_H_
#define CRUX_COMPONENTS_WEBUI_WEBUI_RESOURCES_H_

#include <string_view>

#include "base/containers/span.h"

namespace webui {

struct LocalizedString;
struct ResourcePath;

}  // namespace webui

namespace crux {

base::span<const webui::ResourcePath> GetWebUIResources(
    std::string_view webui_name);

base::span<const webui::LocalizedString> GetWebUILocalizedStrings(
    std::string_view webui_name);

}  // namespace crux

#endif  // CRUX_COMPONENTS_WEBUI_WEBUI_RESOURCES_H_

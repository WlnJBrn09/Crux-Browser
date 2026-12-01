/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_PRIVATE_CDN_PRIVATE_CDN_HELPER_H_
#define CRUX_COMPONENTS_CRUX_PRIVATE_CDN_PRIVATE_CDN_HELPER_H_

#include <string_view>

namespace crux::private_cdn {

bool RemovePadding(std::string_view* padded_string);

}  // namespace crux::private_cdn

#endif  // CRUX_COMPONENTS_CRUX_PRIVATE_CDN_PRIVATE_CDN_HELPER_H_

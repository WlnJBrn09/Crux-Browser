/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_EXTENSIONS_BROWSER_EXTENSION_EVENT_HISTOGRAM_VALUE_H_
#define CRUX_CHROMIUM_SRC_EXTENSIONS_BROWSER_EXTENSION_EVENT_HISTOGRAM_VALUE_H_

// clang-format off
#define ENUM_BOUNDARY                         \
  CRUX_START = 600,                          \
  CRUX_AD_BLOCKED,                           \
  CRUX_WALLET_CREATED,                       \
  CRUX_ON_WALLET_PROPERTIES,                 \
  CRUX_ON_PUBLISHER_DATA,                    \
  CRUX_ON_CURRENT_REPORT,                    \
  CRUX_ON_CRUX_THEME_TYPE_CHANGED,          \
  CRUX_REWARDS_NOTIFICATION_ADDED,           \
  CRUX_REWARDS_NOTIFICATION_DELETED,         \
  CRUX_REWARDS_ALL_NOTIFICATIONS_DELETED,    \
  CRUX_REWARDS_GET_NOTIFICATION,             \
  CRUX_REWARDS_GET_ALL_NOTIFICATIONS,        \
  CRUX_WALLET_FAILED,                        \
  ENUM_BOUNDARY
// clang-format on

#include <extensions/browser/extension_event_histogram_value.h>  // IWYU pragma: export

#undef ENUM_BOUNDARY

#endif  // CRUX_CHROMIUM_SRC_EXTENSIONS_BROWSER_EXTENSION_EVENT_HISTOGRAM_VALUE_H_

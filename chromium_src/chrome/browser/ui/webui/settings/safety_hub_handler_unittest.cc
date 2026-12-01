/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ui/safety_hub/safety_hub_test_util.h"
#include "components/content_settings/core/common/content_settings_types.h"

// clang-format off
#define FILE_SYSTEM_ACCESS_EXTENDED_PERMISSION      \
  FILE_SYSTEM_ACCESS_EXTENDED_PERMISSION,           \
      ContentSettingsType::CRUX_FINGERPRINTING_V2, \
      ContentSettingsType::CRUX_HTTPS_UPGRADE
// clang-format on

#define MIDI                                                         \
  CRUX_WEBCOMPAT_NONE, ContentSettingsType::CRUX_WEBCOMPAT_AUDIO,  \
      ContentSettingsType::CRUX_WEBCOMPAT_CANVAS,                   \
      ContentSettingsType::CRUX_WEBCOMPAT_DEVICE_MEMORY,            \
      ContentSettingsType::CRUX_WEBCOMPAT_EVENT_SOURCE_POOL,        \
      ContentSettingsType::CRUX_WEBCOMPAT_FONT,                     \
      ContentSettingsType::CRUX_WEBCOMPAT_HARDWARE_CONCURRENCY,     \
      ContentSettingsType::CRUX_WEBCOMPAT_KEYBOARD,                 \
      ContentSettingsType::CRUX_WEBCOMPAT_LANGUAGE,                 \
      ContentSettingsType::CRUX_WEBCOMPAT_MEDIA_DEVICES,            \
      ContentSettingsType::CRUX_WEBCOMPAT_PLUGINS,                  \
      ContentSettingsType::CRUX_WEBCOMPAT_SCREEN,                   \
      ContentSettingsType::CRUX_WEBCOMPAT_SPEECH_SYNTHESIS,         \
      ContentSettingsType::CRUX_WEBCOMPAT_USB_DEVICE_SERIAL_NUMBER, \
      ContentSettingsType::CRUX_WEBCOMPAT_USER_AGENT,               \
      ContentSettingsType::CRUX_WEBCOMPAT_WEBGL,                    \
      ContentSettingsType::CRUX_WEBCOMPAT_WEBGL2,                   \
      ContentSettingsType::CRUX_WEBCOMPAT_WEBGPU,                   \
      ContentSettingsType::CRUX_WEBCOMPAT_WEB_SOCKETS_POOL,         \
      ContentSettingsType::CRUX_WEBCOMPAT_ALL, ContentSettingsType::MIDI

#include <chrome/browser/ui/webui/settings/safety_hub_handler_unittest.cc>
#undef FILE_SYSTEM_ACCESS_EXTENDED_PERMISSION
#undef MIDI

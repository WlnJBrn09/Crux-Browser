/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_PLATFORM_WEB_CONTENT_SETTINGS_CLIENT_H_
#define CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_PLATFORM_WEB_CONTENT_SETTINGS_CLIENT_H_

#include "crux/components/crux_shields/core/common/shields_settings.mojom.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "third_party/blink/public/platform/web_security_origin.h"

#define AllowStorageAccessSync                                              \
  AllowAutoplay(bool play_requested) {                                      \
    return true;                                                            \
  }                                                                         \
  virtual bool IsCosmeticFilteringEnabled() {                               \
    return false;                                                           \
  }                                                                         \
  virtual bool IsFirstPartyCosmeticFilteringEnabled() {                     \
    return false;                                                           \
  }                                                                         \
  virtual crux_shields::mojom::ShieldsSettingsPtr GetCruxShieldsSettings( \
      ContentSettingsType webcompat_settings_type) {                        \
    return crux_shields::mojom::ShieldsSettingsPtr();                      \
  }                                                                         \
  virtual bool IsReduceLanguageEnabled() {                                  \
    return false;                                                           \
  }                                                                         \
  virtual blink::WebSecurityOrigin GetEphemeralStorageOriginSync() {        \
    return blink::WebSecurityOrigin();                                      \
  }                                                                         \
  virtual bool HasContentSettingsRules() const {                            \
    return false;                                                           \
  }                                                                         \
  virtual bool AllowScript(bool enabled_per_settings) {                     \
    return enabled_per_settings;                                            \
  }                                                                         \
  virtual bool AllowScriptFromSource(bool enabled_per_settings,             \
                                     const blink::WebURL& script_url) {     \
    return enabled_per_settings;                                            \
  }                                                                         \
  virtual bool AllowHidRequestDeviceWithoutTransientActivation() {          \
    return false;                                                           \
  }                                                                         \
  virtual bool AllowStorageAccessSync

#include <third_party/blink/public/platform/web_content_settings_client.h>  // IWYU pragma: export

#undef AllowStorageAccessSync

#endif  // CRUX_CHROMIUM_SRC_THIRD_PARTY_BLINK_PUBLIC_PLATFORM_WEB_CONTENT_SETTINGS_CLIENT_H_

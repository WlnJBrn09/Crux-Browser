/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#define CRUX_GET_GUEST_VIEW_DEFAULT_CONTENT_SETTING_RULES                    \
  rules->fingerprinting_rules.push_back(ContentSettingPatternSource(          \
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(), \
      content_settings::ContentSettingToValue(CONTENT_SETTING_ALLOW),         \
      content_settings::ProviderType::kNone, incognito));                     \
  rules->crux_shields_rules.push_back(ContentSettingPatternSource(           \
      ContentSettingsPattern::Wildcard(), ContentSettingsPattern::Wildcard(), \
      content_settings::ContentSettingToValue(CONTENT_SETTING_ALLOW),         \
      content_settings::ProviderType::kNone, incognito));

#include <chrome/browser/content_settings/page_specific_content_settings_delegate.cc>

#undef CRUX_GET_GUEST_VIEW_DEFAULT_CONTENT_SETTING_RULES

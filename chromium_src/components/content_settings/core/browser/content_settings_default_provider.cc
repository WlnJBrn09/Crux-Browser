/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/content_settings/core/browser/crux_content_settings_utils.h"
#include "build/build_config.h"
#include "components/prefs/pref_service.h"
#include "components/prefs/pref_value_map.h"

#if !BUILDFLAG(IS_IOS)
#define CRUX_DISCARD_OR_MIGRATE_OBSOLETE_PREFERENCES           \
  const std::string& autoplay_pref =                            \
      GetPrefName(ContentSettingsType::AUTOPLAY);               \
  if (IntToContentSetting(prefs_->GetInteger(autoplay_pref)) == \
      ContentSetting::CONTENT_SETTING_ASK) {                    \
    prefs_->ClearPref(autoplay_pref);                           \
  }
#else
#define CRUX_DISCARD_OR_MIGRATE_OBSOLETE_PREFERENCES
#endif

#define CRUX_DEFAULT_PROVIDER_READ_FROM_PREF          \
  if (IsCruxValidDefaultValue(content_type, value)) { \
    return value.Clone();                              \
  }

namespace {

bool IsCruxValidDefaultValue(ContentSettingsType content_type,
                              const base::Value& value) {
  return value.is_dict() &&
         content_settings::IsShieldsContentSettingsType(content_type);
}

}  // namespace

#include <components/content_settings/core/browser/content_settings_default_provider.cc>
#undef CRUX_DEFAULT_PROVIDER_READ_FROM_PREF
#undef CRUX_DISCARD_OR_MIGRATE_OBSOLETE_PREFERENCES

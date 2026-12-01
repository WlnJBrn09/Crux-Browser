/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_site_settings_handler.h"

#include <string>

#include "base/check_op.h"
#include "base/values.h"
#include "crux/components/crux_shields/content/browser/crux_shields_util.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/ui/webui/settings/site_settings_helper.h"
#include "components/grit/crux_components_strings.h"
#include "ui/base/l10n/l10n_util.h"

namespace settings {

namespace {
constexpr char kIsValidKey[] = "isValid";
constexpr char kReasonKey[] = "reason";
}  // namespace

CruxSiteSettingsHandler::CruxSiteSettingsHandler(Profile* profile)
    : SiteSettingsHandler(profile) {}

CruxSiteSettingsHandler::~CruxSiteSettingsHandler() = default;

void CruxSiteSettingsHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "isPatternValidForType",
      base::BindRepeating(
          &CruxSiteSettingsHandler::HandleIsPatternValidForType,
          base::Unretained(this)));

  SiteSettingsHandler::RegisterMessages();
}

bool CruxSiteSettingsHandler::IsPatternValidForCruxContentType(
    ContentSettingsType content_type,
    const std::string& pattern_string) {
  if (content_type != ContentSettingsType::CRUX_SHIELDS) {
    return true;
  }
  return (pattern_string.find('*') == std::string::npos);
}

void CruxSiteSettingsHandler::HandleIsPatternValidForType(
    const base::ListValue& args) {
  CHECK_EQ(3U, args.size());
  const base::Value& callback_id = args[0];
  const std::string& pattern_string = args[1].GetString();
  const std::string& type = args[2].GetString();

  ContentSettingsType content_type =
      site_settings::ContentSettingsTypeFromGroupName(type);

  if (!IsPatternValidForCruxContentType(content_type, pattern_string)) {
    base::DictValue return_value;
    return_value.Set(kIsValidKey, base::Value(false));
    return_value.Set(kReasonKey, base::Value(l10n_util::GetStringUTF8(
                                     IDS_CRUX_SHIELDS_NOT_VALID_ADDRESS)));
    AllowJavascript();
    ResolveJavascriptCallback(callback_id, return_value);
    return;
  }

  SiteSettingsHandler::HandleIsPatternValidForType(args);
}

void CruxSiteSettingsHandler::RemoveNonModelData(
    const std::vector<url::Origin>& origins) {
  SiteSettingsHandler::RemoveNonModelData(origins);

  auto* settings_map = HostContentSettingsMapFactory::GetForProfile(profile_);
  for (const auto& origin : origins) {
    const auto& url = origin.GetURL();
    // base::Value() is a default value which removes the setting internally.
    settings_map->SetWebsiteSettingDefaultScope(
        url, url, ContentSettingsType::CRUX_SHIELDS_METADATA, base::Value());
  }
}

}  // namespace settings

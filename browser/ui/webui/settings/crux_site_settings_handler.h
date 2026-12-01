/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SITE_SETTINGS_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SITE_SETTINGS_HANDLER_H_

#include <string>
#include <vector>

#include "chrome/browser/ui/webui/settings/site_settings_handler.h"

namespace content {
class WebUI;
}  // namespace content

namespace settings {

class CruxSiteSettingsHandler : public SiteSettingsHandler {
 public:
  explicit CruxSiteSettingsHandler(Profile* profile);

  CruxSiteSettingsHandler(const CruxSiteSettingsHandler&) = delete;
  CruxSiteSettingsHandler& operator=(const CruxSiteSettingsHandler&) = delete;

  ~CruxSiteSettingsHandler() override;

  // SettingsPageUIHandler:
  void RegisterMessages() override;

  // Returns whether the pattern is valid given the type.
  void HandleIsPatternValidForType(const base::ListValue& args);

  bool IsPatternValidForCruxContentType(ContentSettingsType content_type,
                                         const std::string& pattern_string);

  void RemoveNonModelData(const std::vector<url::Origin>& origins) override;

  // Exposes the protected WebUIMessageHandler::set_web_ui() to tests.
  void set_web_ui_for_testing(content::WebUI* web_ui) { set_web_ui(web_ui); }
};

}  // namespace settings

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_SITE_SETTINGS_HANDLER_H_

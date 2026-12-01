/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_
#define CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_

#include "base/memory/raw_ref.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"

namespace content {
class WebUI;
}  // namespace content

namespace crux_account {

// Opens the Crux Account dialog on behalf of the rows in crux://settings.
// The rows and the flows live in different WebUIs here, so the dialog is opened
// over the settings page rather than by the Crux Account WebUI itself.
class CruxAccountDialogOpener : public mojom::DialogOpener {
 public:
  explicit CruxAccountDialogOpener(content::WebUI& web_ui);

  ~CruxAccountDialogOpener() override;

 private:
  // crux_account::mojom::DialogOpener:
  void OpenDialog(mojom::DialogMode dialog_mode) override;

  const raw_ref<content::WebUI> web_ui_;
};

}  // namespace crux_account

#endif  // CRUX_BROWSER_UI_WEBUI_SETTINGS_CRUX_ACCOUNT_CRUX_ACCOUNT_DIALOG_OPENER_H_

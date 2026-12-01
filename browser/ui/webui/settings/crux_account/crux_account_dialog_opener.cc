/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_account/crux_account_dialog_opener.h"

#include "base/check_deref.h"
#include "crux/browser/ui/crux_account/crux_account_dialog_opener.h"
#include "content/public/browser/web_ui.h"

namespace crux_account {

CruxAccountDialogOpener::CruxAccountDialogOpener(content::WebUI& web_ui)
    : web_ui_(web_ui) {}

CruxAccountDialogOpener::~CruxAccountDialogOpener() = default;

void CruxAccountDialogOpener::OpenDialog(mojom::DialogMode dialog_mode) {
  OpenCruxAccountDialog(CHECK_DEREF(web_ui_->GetWebContents()), dialog_mode);
}

}  // namespace crux_account

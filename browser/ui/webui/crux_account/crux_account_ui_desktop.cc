/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_account/crux_account_ui_desktop.h"

#include <utility>

#include "base/check.h"
#include "base/check_deref.h"
#include "base/functional/bind.h"
#include "crux/browser/crux_account/crux_account_dialog_mode_holder.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/common/url_constants.h"
#include "ui/web_dialogs/web_dialog_delegate.h"
#include "ui/webui/webui_util.h"

CruxAccountUIDesktop::CruxAccountUIDesktop(content::WebUI* web_ui)
    : CruxAccountUIBase(Profile::FromWebUI(web_ui),
                         base::BindOnce(&webui::SetupWebUIDataSource)),
      ConstrainedWebDialogUI(web_ui) {}

CruxAccountUIDesktop::~CruxAccountUIDesktop() = default;

void CruxAccountUIDesktop::BindInterface(
    mojo::PendingReceiver<crux_account::mojom::DialogController>
        pending_receiver) {
  receiver_.reset();
  receiver_.Bind(std::move(pending_receiver));
}

void CruxAccountUIDesktop::CloseDialog() {
  auto* constrained_delegate = GetConstrainedDelegate();
  auto* web_dialog_delegate = constrained_delegate
                                  ? constrained_delegate->GetWebDialogDelegate()
                                  : nullptr;
  if (!web_dialog_delegate) {
    return;
  }

  web_dialog_delegate->OnDialogClosed("");
  constrained_delegate->OnDialogCloseFromWebUI();
}

void CruxAccountUIDesktop::GetDialogMode(GetDialogModeCallback callback) {
  std::move(callback).Run(
      crux_account::CruxAccountDialogModeHolder::GetDialogMode(
          CHECK_DEREF(web_ui()->GetWebContents())));
}

WEB_UI_CONTROLLER_TYPE_IMPL(CruxAccountUIDesktop)

CruxAccountUIDesktopConfig::CruxAccountUIDesktopConfig()
    : DefaultWebUIConfig(content::kChromeUIScheme, kCruxAccountHost) {
  CHECK(crux_account::features::IsCruxAccountEnabled());
}

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_DESKTOP_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_DESKTOP_H_

#include "crux/browser/crux_account/crux_account_service_factory.h"
#include "crux/components/crux_account/crux_account_ui_base.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "chrome/browser/ui/webui/constrained_web_dialog_ui.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/browser/webui_config.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"

namespace content {
class WebUI;
}  // namespace content

class CruxAccountUIDesktop
    : public CruxAccountUIBase<content::WebUIDataSource,
                                crux_account::CruxAccountServiceFactory>,
      public ConstrainedWebDialogUI,
      public crux_account::mojom::DialogController {
 public:
  using CruxAccountUIBase::BindInterface;

  explicit CruxAccountUIDesktop(content::WebUI* web_ui);

  ~CruxAccountUIDesktop() override;

  void BindInterface(
      mojo::PendingReceiver<crux_account::mojom::DialogController>
          pending_receiver);

 private:
  // crux_account::mojom::DialogController:
  void CloseDialog() override;
  void GetDialogMode(GetDialogModeCallback callback) override;

  mojo::Receiver<crux_account::mojom::DialogController> receiver_{this};

  WEB_UI_CONTROLLER_TYPE_DECL();
};

class CruxAccountUIDesktopConfig
    : public content::DefaultWebUIConfig<CruxAccountUIDesktop> {
 public:
  CruxAccountUIDesktopConfig();
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_DESKTOP_H_

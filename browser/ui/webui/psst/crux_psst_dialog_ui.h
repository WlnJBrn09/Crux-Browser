/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_PSST_CRUX_PSST_DIALOG_UI_H_
#define CRUX_BROWSER_UI_WEBUI_PSST_CRUX_PSST_DIALOG_UI_H_

#include <memory>

#include "base/memory/raw_ptr.h"
#include "crux/browser/psst/psst_ui_desktop_presenter.h"
#include "crux/browser/ui/webui/psst/crux_psst_dialog_handler.h"
#include "crux/components/psst/core/common/constants.h"
#include "crux/components/psst/core/common/psst_ui_common.mojom-shared.h"
#include "chrome/browser/ui/webui/top_chrome/top_chrome_web_ui_controller.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"
#include "ui/web_dialogs/web_dialog_ui.h"

namespace psst {

class CruxPsstDialogUI;
class CruxPsstDialogUIConfig
    : public content::DefaultWebUIConfig<CruxPsstDialogUI> {
 public:
  CruxPsstDialogUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kCruxPsstHost) {}
};

class CruxPsstDialogUI : public ui::MojoWebDialogUI,
                          public psst::mojom::PsstConsentFactory {
 public:
  explicit CruxPsstDialogUI(content::WebUI* web_ui);
  ~CruxPsstDialogUI() override;
  CruxPsstDialogUI(const CruxPsstDialogUI&) = delete;
  CruxPsstDialogUI& operator=(const CruxPsstDialogUI&) = delete;

  void BindInterface(
      mojo::PendingReceiver<psst::mojom::PsstConsentFactory> receiver);

  void Close();

 private:
  friend class PsstTabWebContentsObserverBrowserTest;
  void CreatePsstConsentHandler(
      ::mojo::PendingReceiver<psst::mojom::PsstConsentHelper>
          psst_consent_helper,
      ::mojo::PendingRemote<psst::mojom::PsstConsentDialog> psst_consent_dialog,
      psst::mojom::PsstConsentFactory::CreatePsstConsentHandlerCallback
          callback) override;

  raw_ptr<PsstUiDesktopPresenter::PsstUiDesktopDelegate>
      desktop_dialog_delegate_;
  std::unique_ptr<CruxPsstDialogHandler> psst_consent_handler_;
  mojo::Receiver<psst::mojom::PsstConsentFactory>
      psst_consent_factory_receiver_{this};

  WEB_UI_CONTROLLER_TYPE_DECL();
};

}  // namespace psst

#endif  // CRUX_BROWSER_UI_WEBUI_PSST_CRUX_PSST_DIALOG_UI_H_

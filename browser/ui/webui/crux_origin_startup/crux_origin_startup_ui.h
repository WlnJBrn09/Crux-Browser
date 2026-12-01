/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_ORIGIN_STARTUP_CRUX_ORIGIN_STARTUP_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_ORIGIN_STARTUP_CRUX_ORIGIN_STARTUP_UI_H_

#include "crux/components/crux_origin/buildflags/buildflags.h"

static_assert(BUILDFLAG(IS_CRUX_ORIGIN_BRANDED));

#include <memory>

#include "base/functional/callback.h"
#include "crux/components/crux_origin/mojom/crux_origin_startup.mojom.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "ui/webui/mojo_web_ui_controller.h"

inline constexpr char kCruxOriginStartupURL[] =
    "chrome://crux-origin-startup/";
inline constexpr char kCruxOriginStartupHost[] = "crux-origin-startup";

class CruxOriginStartupHandler;

namespace content {
class BrowserContext;
class WebUI;
}  // namespace content

class CruxOriginStartupUI : public ui::MojoWebUIController {
 public:
  explicit CruxOriginStartupUI(content::WebUI* web_ui);
  ~CruxOriginStartupUI() override;

  CruxOriginStartupUI(const CruxOriginStartupUI&) = delete;
  CruxOriginStartupUI& operator=(const CruxOriginStartupUI&) = delete;

  void BindInterface(
      mojo::PendingReceiver<crux_origin::mojom::CruxOriginStartupHandler>
          receiver);

  using OpenBuyWindowCallback = base::RepeatingClosure;
  using CloseDialogCallback = base::OnceClosure;

  // Set callbacks from the view that hosts this WebUI. Called after
  // construction because the WebUI controller is framework-created, but the
  // view supplies the SKU browser context and close/buy callbacks once the
  // DOM is loaded. A pending_receiver_ bridges the gap if mojo binds first.
  // |sku_browser_context| is a regular profile's context for SKU service
  // (the system profile used for WebUI doesn't support SKU).
  void SetCallbacks(content::BrowserContext* sku_browser_context,
                    OpenBuyWindowCallback open_buy_window_callback,
                    CloseDialogCallback close_dialog_callback);

 private:
  void CreateHandler(content::BrowserContext* sku_browser_context,
                     OpenBuyWindowCallback open_buy_window_callback,
                     CloseDialogCallback close_dialog_callback);

  std::unique_ptr<CruxOriginStartupHandler> handler_;
  mojo::PendingReceiver<crux_origin::mojom::CruxOriginStartupHandler>
      pending_receiver_;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

class CruxOriginStartupUIConfig
    : public content::DefaultWebUIConfig<CruxOriginStartupUI> {
 public:
  CruxOriginStartupUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kCruxOriginStartupHost) {}
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_ORIGIN_STARTUP_CRUX_ORIGIN_STARTUP_UI_H_

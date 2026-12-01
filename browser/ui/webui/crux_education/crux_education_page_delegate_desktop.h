/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_DELEGATE_DESKTOP_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_DELEGATE_DESKTOP_H_

#include "base/memory/raw_ref.h"
#include "crux/browser/ui/webui/crux_browser_command/crux_browser_command_handler.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"
#include "url/gurl.h"

class BrowserWindowInterface;

namespace crux_education {

// Handles browser-level requests from the Crux Education WebUI.
class CruxEducationPageDelegateDesktop
    : public CruxBrowserCommandHandler::Delegate {
 public:
  explicit CruxEducationPageDelegateDesktop(
      BrowserWindowInterface& window_interface);
  ~CruxEducationPageDelegateDesktop() override;

  void OpenURL(const GURL& url,
               ui::mojom::WindowOpenDisposition disposition) override;
  void OpenRewardsPanel() override;
  void OpenVPNPanel() override;
#if BUILDFLAG(ENABLE_AI_CHAT)
  void OpenAIChat() override;
#endif

 private:
  // The browser window interface for tab w/ crux_education's WebUI.
  raw_ref<BrowserWindowInterface> window_interface_;
};

}  // namespace crux_education

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_EDUCATION_CRUX_EDUCATION_PAGE_DELEGATE_DESKTOP_H_

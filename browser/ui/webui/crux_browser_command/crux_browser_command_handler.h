/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// based on //chrome/browser/ui/webui/browser_command/browser_command_handler.h

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_BROWSER_COMMAND_CRUX_BROWSER_COMMAND_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_BROWSER_COMMAND_CRUX_BROWSER_COMMAND_HANDLER_H_

#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/ui/webui/resources/js/crux_browser_command/crux_browser_command.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"
#include "url/gurl.h"

class Profile;

class CruxBrowserCommandHandler
    : public crux_browser_command::mojom::CruxBrowserCommandHandler {
 public:
  // Handles platform-specific browser-level education tasks.
  class Delegate {
   public:
    virtual ~Delegate() = default;
    virtual void OpenURL(const GURL& url,
                         ui::mojom::WindowOpenDisposition disposition) = 0;
    virtual void OpenRewardsPanel() = 0;
    virtual void OpenVPNPanel() = 0;
#if BUILDFLAG(ENABLE_AI_CHAT)
    virtual void OpenAIChat() = 0;
#endif
  };

  CruxBrowserCommandHandler(
      mojo::PendingReceiver<
          crux_browser_command::mojom::CruxBrowserCommandHandler>
          pending_page_handler,
      Profile* profile,
      std::vector<crux_browser_command::mojom::Command> supported_commands,
      std::unique_ptr<Delegate> delegate);

  ~CruxBrowserCommandHandler() override;

  // crux_browser_command::mojom::CruxBrowserCommandHandler:
  void CanExecuteCommand(crux_browser_command::mojom::Command command_id,
                         CanExecuteCommandCallback callback) override;
  void ExecuteCommand(crux_browser_command::mojom::Command command_id,
                      ExecuteCommandCallback callback) override;

 private:
  raw_ptr<Profile> profile_;
  std::vector<crux_browser_command::mojom::Command> supported_commands_;
  std::unique_ptr<Delegate> delegate_;
  mojo::Receiver<crux_browser_command::mojom::CruxBrowserCommandHandler>
      page_handler_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_BROWSER_COMMAND_CRUX_BROWSER_COMMAND_HANDLER_H_

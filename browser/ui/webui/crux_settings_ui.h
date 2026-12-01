/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_SETTINGS_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_SETTINGS_UI_H_

#include <memory>
#include <utility>
#include <vector>

#include "base/functional/bind.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "crux/components/crux_origin/mojom/crux_origin_settings.mojom.h"
#include "crux/components/commands/common/commands.mojom.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/email_aliases/buildflags/buildflags.h"
#include "crux/components/traffic_control/buildflags/buildflags.h"
#include "chrome/browser/ui/webui/settings/settings_ui.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/self_owned_receiver.h"
#include "ui/webui/resources/cr_components/color_change_listener/color_change_listener.mojom.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/mojom/customization_settings.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/ollama.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/settings_helper.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/core/mojom/containers.mojom.h"
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
#include "crux/components/traffic_control/core/mojom/traffic_control.mojom-forward.h"
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
#include "crux/components/email_aliases/email_aliases.mojom.h"
#endif

class CruxSettingsUI;

namespace content {
class WebUIDataSource;
}

class Profile;

class CruxSettingsUIConfig
    : public content::DefaultWebUIConfig<CruxSettingsUI> {
 public:
  CruxSettingsUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme,
                           chrome::kChromeUISettingsHost) {}
};

class CruxSettingsUI : public settings::SettingsUI {
 public:
  explicit CruxSettingsUI(content::WebUI* web_ui);
  CruxSettingsUI(const CruxSettingsUI&) = delete;
  CruxSettingsUI& operator=(const CruxSettingsUI&) = delete;
  ~CruxSettingsUI() override;

  static void AddResources(content::WebUIDataSource* html_source,
                           Profile* profile);
  static bool& ShouldExposeElementsForTesting();

  void BindInterface(
      mojo::PendingReceiver<commands::mojom::CommandsService> pending_receiver);
#if BUILDFLAG(ENABLE_AI_CHAT)
  void BindInterface(mojo::PendingReceiver<ai_chat::mojom::AIChatSettingsHelper>
                         pending_receiver);
  void BindInterface(
      mojo::PendingReceiver<ai_chat::mojom::CustomizationSettingsHandler>
          pending_receiver);
  void BindInterface(
      mojo::PendingReceiver<ai_chat::mojom::OllamaService> pending_receiver);
#endif
  void BindInterface(mojo::PendingReceiver<crux_account::mojom::Authentication>
                         pending_receiver);
  void BindInterface(mojo::PendingReceiver<crux_account::mojom::DialogOpener>
                         pending_receiver);

#if BUILDFLAG(ENABLE_CONTAINERS)
  void BindInterface(
      mojo::PendingReceiver<containers::mojom::ContainersSettingsHandler>
          pending_receiver);
#endif

#if BUILDFLAG(ENABLE_TRAFFIC_CONTROL)
  void BindInterface(mojo::PendingReceiver<
                     traffic_control::mojom::TrafficControlSettingsHandler>
                         pending_receiver);
#endif

#if BUILDFLAG(ENABLE_EMAIL_ALIASES)
  void BindInterface(
      mojo::PendingReceiver<email_aliases::mojom::EmailAliasesService>
          pending_receiver);
  void BindInterface(
      mojo::PendingReceiver<email_aliases::mojom::EmailAliasesMetrics>
          pending_receiver);
#endif

  void BindInterface(
      mojo::PendingReceiver<crux_origin::mojom::CruxOriginSettingsHandler>
          pending_receiver);

 private:
  // Makes a self-owned receiver and tracks it for cleanup. This guarantees the
  // handler is destroyed before its dependencies, preventing dangling pointers
  // during teardown.
  template <typename Interface, typename Impl>
  void MakeOwnedReceiver(std::unique_ptr<Impl> impl,
                         mojo::PendingReceiver<Interface> receiver) {
    auto ref =
        mojo::MakeSelfOwnedReceiver(std::move(impl), std::move(receiver));

    receiver_cleanup_runners_.emplace_back(base::BindOnce(
        [](mojo::SelfOwnedReceiverRef<Interface> r) {
          if (r) {
            r->Close();
          }
        },
        std::move(ref)));
  }

  // Ensure the mojo receivers are destroyed when the UI is destroyed.
  std::vector<base::ScopedClosureRunner> receiver_cleanup_runners_;
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_SETTINGS_UI_H_

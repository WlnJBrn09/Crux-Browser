// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_CRUX_NEW_TAB_PAGE_UI_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_CRUX_NEW_TAB_PAGE_UI_H_

#include <memory>

#include "crux/browser/ui/webui/crux_new_tab_page_refresh/crux_new_tab_page.mojom.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "components/omnibox/browser/searchbox.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/components/crux_rewards/core/mojom/rewards_page.mojom.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/mojom/ai_chat.mojom.h"
#include "crux/components/ai_chat/core/common/mojom/bookmarks.mojom-forward.h"
#include "crux/components/ai_chat/core/common/mojom/history.mojom-forward.h"
#include "crux/components/ai_chat/core/common/mojom/tab_tracker.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/crux_news.mojom-forward.h"
#endif
#include "crux/components/ntp_background_images/browser/mojom/ntp_background_images.mojom.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "ui/webui/mojo_web_ui_controller.h"

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
namespace ai_chat {
class AIChatUIPageHandler;
class BookmarksPageHandler;
class HistoryUIHandler;
}  // namespace ai_chat
#endif

namespace ntp_background_images {
class NTPDynamicNewTabTakeoverAdEventHandler;
}

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
namespace crux_rewards {
class RewardsPageHandler;
}
#endif

namespace contextual_search {
class ContextualSearchSessionHandle;
}  // namespace contextual_search

class RealboxHandler;

// The Web UI controller for the Crux new tab page.
class CruxNewTabPageUI : public ui::MojoWebUIController,
                          public searchbox::mojom::PageHandlerFactory {
 public:
  explicit CruxNewTabPageUI(content::WebUI* web_ui);
  ~CruxNewTabPageUI() override;

  void BindInterface(
      mojo::PendingReceiver<
          crux_new_tab_page_refresh::mojom::NewTabPageHandler> receiver);

  void BindInterface(
      mojo::PendingReceiver<
          ntp_background_images::mojom::SponsoredContentAdEventHandler>
          receiver);

  // Instantiates the implementor of the searchbox::mojom::PageHandlerFactory
  // mojo interface passing the pending receiver that will be internally bound.
  void BindInterface(mojo::PendingReceiver<searchbox::mojom::PageHandlerFactory>
                         pending_receiver);

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  void BindInterface(
      mojo::PendingReceiver<crux_rewards::mojom::RewardsPageHandler> receiver);
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  void BindInterface(
      mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver);
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
  void BindInterface(
      mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler> receiver);
#endif

  // Returns a reference to the owned contextual search session handle for
  // `realbox_handler_`.
  contextual_search::ContextualSearchSessionHandle*
  GetContextualSessionHandle();

#if BUILDFLAG(ENABLE_AI_CHAT)
  void BindInterface(
      mojo::PendingReceiver<ai_chat::mojom::AIChatUIHandler> receiver);

  void BindInterface(mojo::PendingReceiver<ai_chat::mojom::Service> receiver);

  void BindInterface(mojo::PendingReceiver<ai_chat::mojom::TabTrackerService>
                         pending_receiver);

  void BindInterface(mojo::PendingReceiver<ai_chat::mojom::BookmarksPageHandler>
                         pending_receiver);

  void BindInterface(
      mojo::PendingReceiver<ai_chat::mojom::HistoryUIHandler> pending_receiver);
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

 private:
  // searchbox::mojom::PageHandlerFactory:
  void CreatePageHandler(
      mojo::PendingRemote<searchbox::mojom::Page> pending_page,
      mojo::PendingReceiver<searchbox::mojom::PageHandler> pending_page_handler)
      override;

  // Must outlive `realbox_handler_`.
  std::unique_ptr<contextual_search::ContextualSearchSessionHandle>
      session_handle_;

  std::unique_ptr<crux_new_tab_page_refresh::mojom::NewTabPageHandler>
      page_handler_;
  std::unique_ptr<ntp_background_images::NTPDynamicNewTabTakeoverAdEventHandler>
      sponsored_content_ad_event_handler_;
  std::unique_ptr<RealboxHandler> realbox_handler_;
  mojo::Receiver<searchbox::mojom::PageHandlerFactory>
      searchbox_page_factory_receiver_{this};
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  std::unique_ptr<crux_rewards::RewardsPageHandler> rewards_page_handler_;
#endif
#if BUILDFLAG(ENABLE_AI_CHAT)
  std::unique_ptr<ai_chat::AIChatUIPageHandler> ai_chat_page_handler_;
  std::unique_ptr<ai_chat::BookmarksPageHandler> bookmarks_page_handler_;
  std::unique_ptr<ai_chat::HistoryUIHandler> history_ui_handler_;
#endif
  bool was_restored_ = false;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_NEW_TAB_PAGE_REFRESH_CRUX_NEW_TAB_PAGE_UI_H_

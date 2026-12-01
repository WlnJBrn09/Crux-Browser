// Copyright (c) 2019 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_UI_H_
#define CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_UI_H_

#include <memory>
#include <string>

#include "base/memory/raw_ptr.h"
#include "crux/components/crux_new_tab_ui/crux_new_tab_page.mojom.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "components/omnibox/browser/searchbox.mojom.h"
#include "components/regional_capabilities/regional_capabilities_service.h"
#include "content/public/browser/web_ui_controller.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "ui/webui/mojo_web_ui_controller.h"

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/crux_news.mojom.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/common/mojom/crux_vpn.mojom.h"  // nogncheck
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

namespace crux_ads {
class AdsService;
}  // namespace crux_ads

namespace ntp_background_images {
class NTPDynamicNewTabTakeoverAdEventHandler;
class ViewCounterService;
}  // namespace ntp_background_images

namespace contextual_search {
class ContextualSearchSessionHandle;
}  // namespace contextual_search

class RealboxHandler;

class CruxNewTabPageHandler;

class CruxNewTabUI : public ui::MojoWebUIController,
                      public searchbox::mojom::PageHandlerFactory,
                      public crux_new_tab_page::mojom::PageHandlerFactory {
 public:
  CruxNewTabUI(content::WebUI* web_ui,
                std::string_view name,
                crux_ads::AdsService* ads_service,
                ntp_background_images::ViewCounterService* view_counter_service,
                regional_capabilities::RegionalCapabilitiesService*
                    regional_capabilities);
  ~CruxNewTabUI() override;
  CruxNewTabUI(const CruxNewTabUI&) = delete;
  CruxNewTabUI& operator=(const CruxNewTabUI&) = delete;

  // Instantiates the implementor of the mojo
  // interface passing the pending receiver that will be internally bound.
#if BUILDFLAG(ENABLE_CRUX_NEWS)
  void BindInterface(
      mojo::PendingReceiver<crux_news::mojom::CruxNewsController> receiver);
#endif

  void BindInterface(
      mojo::PendingReceiver<crux_new_tab_page::mojom::PageHandlerFactory>
          pending_receiver);

  // Instantiates the implementor of the searchbox::mojom::PageHandlerFactory
  // mojo interface passing the pending receiver that will be internally bound.
  void BindInterface(mojo::PendingReceiver<searchbox::mojom::PageHandlerFactory>
                         pending_receiver);

#if BUILDFLAG(ENABLE_CRUX_VPN)
  void BindInterface(mojo::PendingReceiver<crux_vpn::mojom::ServiceHandler>
                         pending_vpn_service_handler);
#endif

  // Returns a reference to the owned contextual search session handle for
  // `realbox_handler_`.
  contextual_search::ContextualSearchSessionHandle*
  GetContextualSessionHandle();

 private:
  // searchbox::mojom::PageHandlerFactory:
  void CreatePageHandler(
      mojo::PendingRemote<searchbox::mojom::Page> pending_page,
      mojo::PendingReceiver<searchbox::mojom::PageHandler> pending_page_handler)
      override;

  // new_tab_page::mojom::PageHandlerFactory:
  void CreatePageHandler(
      mojo::PendingRemote<crux_new_tab_page::mojom::Page> pending_page,
      mojo::PendingReceiver<crux_new_tab_page::mojom::PageHandler>
          pending_page_handler,
      mojo::PendingReceiver<crux_new_tab_page::mojom::NewTabMetrics>
          pending_new_tab_metrics,
      mojo::PendingReceiver<
          ntp_background_images::mojom::SponsoredContentAdEventHandler>
          pending_sponsored_content_ad_event_handler) override;

  // Must outlive `realbox_handler_`.
  std::unique_ptr<contextual_search::ContextualSearchSessionHandle>
      session_handle_;

  std::unique_ptr<CruxNewTabPageHandler> page_handler_;
  std::unique_ptr<RealboxHandler> realbox_handler_;
  mojo::Receiver<searchbox::mojom::PageHandlerFactory>
      searchbox_page_factory_receiver_{this};
  mojo::Receiver<crux_new_tab_page::mojom::PageHandlerFactory>
      page_factory_receiver_;
  std::unique_ptr<ntp_background_images::NTPDynamicNewTabTakeoverAdEventHandler>
      sponsored_content_ad_event_handler_;
  raw_ptr<regional_capabilities::RegionalCapabilitiesService>
      regional_capabilities_ = nullptr;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // CRUX_BROWSER_UI_WEBUI_NEW_TAB_PAGE_CRUX_NEW_TAB_UI_H_

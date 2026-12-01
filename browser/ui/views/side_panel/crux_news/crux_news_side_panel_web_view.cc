// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/views/side_panel/crux_news/crux_news_side_panel_web_view.h"

#include "base/check.h"
#include "crux/browser/ui/webui/crux_news/crux_news_ui.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/navigator/browser_navigator.h"
#include "chrome/browser/ui/navigator/browser_navigator_params.h"
#include "chrome/browser/ui/views/side_panel/side_panel_web_ui_view.h"
#include "chrome/browser/ui/webui/webui_embedding_context.h"
#include "components/grit/crux_components_strings.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"
#include "ui/base/page_transition_types.h"
#include "url/gurl.h"

using SidePanelWebUIViewT_CruxNewsUI = SidePanelWebUIViewT<CruxNewsUI>;
BEGIN_TEMPLATE_METADATA(SidePanelWebUIViewT_CruxNewsUI, SidePanelWebUIViewT)
END_METADATA

namespace {

// The sidebar requests a new tab either by opening a `_blank` link (which
// arrives as a new-tab disposition) or via `window.open()`. Everything else
// (plain link clicks) should navigate the main browser's active tab.
bool ShouldOpenInNewTab(ui::mojom::WindowOpenDisposition disposition) {
  return disposition == ui::mojom::WindowOpenDisposition::kNewForegroundTab ||
         disposition == ui::mojom::WindowOpenDisposition::kNewBackgroundTab;
}

}  // namespace

// static
std::unique_ptr<views::View> CruxNewsSidePanelWebView::CreateView(
    Profile* profile,
    SidePanelEntryScope& scope) {
  CHECK(profile);
  auto web_view = std::make_unique<CruxNewsSidePanelWebView>(
      scope, std::make_unique<WebUIContentsWrapperT<CruxNewsUI>>(
                 GURL(kCruxNewsURL), profile, IDS_CRUX_NEWS_TITLE,
                 /*esc_closes_ui=*/false));
  web_view->ShowUI();
  return web_view;
}

CruxNewsSidePanelWebView::CruxNewsSidePanelWebView(
    SidePanelEntryScope& scope,
    std::unique_ptr<WebUIContentsWrapperT<CruxNewsUI>> contents_wrapper)
    : SidePanelWebUIViewT<CruxNewsUI>(scope,
                                       base::RepeatingClosure(),
                                       base::RepeatingClosure(),
                                       std::move(contents_wrapper)) {}

CruxNewsSidePanelWebView::~CruxNewsSidePanelWebView() = default;

content::WebContents* CruxNewsSidePanelWebView::AddNewContents(
    content::WebContents* source,
    std::unique_ptr<content::WebContents> new_contents,
    const GURL& target_url,
    ui::mojom::WindowOpenDisposition disposition,
    const blink::mojom::WindowFeatures& window_features,
    bool user_gesture,
    bool* was_blocked) {
  auto* browser = webui::GetBrowserWindowInterface(source);
  if (!browser) {
    return nullptr;
  }

  // `window.open()` from the sidebar (opening an article in a new tab, or a
  // ctrl/middle-click) opens a new tab in the main browser window rather than
  // spawning a popup attached to the side panel; any other request navigates
  // the main browser's active tab.
  NavigateParams params(browser, target_url, ui::PAGE_TRANSITION_LINK);
  params.disposition = ShouldOpenInNewTab(disposition)
                           ? ui::mojom::WindowOpenDisposition::kNewForegroundTab
                           : ui::mojom::WindowOpenDisposition::kCurrentTab;
  params.window_action = NavigateParams::WindowAction::kNoAction;
  params.user_gesture = user_gesture;
  Navigate(&params);
  return params.navigated_or_inserted_contents;
}

content::WebContents* CruxNewsSidePanelWebView::OpenURLFromTab(
    content::WebContents* source,
    const content::OpenURLParams& params,
    base::OnceCallback<void(content::NavigationHandle&)>
        navigation_handle_callback) {
  auto* browser = webui::GetBrowserWindowInterface(source);
  if (!browser) {
    return WebUIContentsWrapper::Host::OpenURLFromTab(
        source, params, std::move(navigation_handle_callback));
  }

  // Route the navigation to the main browser window rather than the side
  // panel's own WebContents. New-tab requests (opening articles in a new tab,
  // or ctrl/middle-clicking a link) are honored as a new tab in that window;
  // everything else navigates its active tab.
  content::OpenURLParams new_params(params);
  if (!ShouldOpenInNewTab(new_params.disposition)) {
    new_params.disposition = ui::mojom::WindowOpenDisposition::kCurrentTab;
  }
  return browser->OpenURL(new_params, std::move(navigation_handle_callback));
}

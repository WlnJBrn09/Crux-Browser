// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_NEWS_CRUX_NEWS_SIDE_PANEL_WEB_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_NEWS_CRUX_NEWS_SIDE_PANEL_WEB_VIEW_H_

#include <memory>

#include "chrome/browser/ui/views/side_panel/side_panel_web_ui_view.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"

class CruxNewsUI;
class Profile;

class CruxNewsSidePanelWebView : public SidePanelWebUIViewT<CruxNewsUI> {
 public:
  static std::unique_ptr<views::View> CreateView(Profile* profile,
                                                 SidePanelEntryScope& scope);

  CruxNewsSidePanelWebView(
      SidePanelEntryScope& scope,
      std::unique_ptr<WebUIContentsWrapperT<CruxNewsUI>> contents_wrapper);
  CruxNewsSidePanelWebView(const CruxNewsSidePanelWebView&) = delete;
  CruxNewsSidePanelWebView& operator=(const CruxNewsSidePanelWebView&) =
      delete;
  ~CruxNewsSidePanelWebView() override;

  // SidePanelWebUIViewT:
  content::WebContents* AddNewContents(
      content::WebContents* source,
      std::unique_ptr<content::WebContents> new_contents,
      const GURL& target_url,
      ui::mojom::WindowOpenDisposition disposition,
      const blink::mojom::WindowFeatures& window_features,
      bool user_gesture,
      bool* was_blocked) override;

  content::WebContents* OpenURLFromTab(
      content::WebContents* source,
      const content::OpenURLParams& params,
      base::OnceCallback<void(content::NavigationHandle&)>
          navigation_handle_callback) override;
};

#endif  // CRUX_BROWSER_UI_VIEWS_SIDE_PANEL_CRUX_NEWS_CRUX_NEWS_SIDE_PANEL_WEB_VIEW_H_

/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_RENDERER_CONTEXT_MENU_CRUX_RENDER_VIEW_CONTEXT_MENU_VIEWS_H_
#define CRUX_BROWSER_UI_VIEWS_RENDERER_CONTEXT_MENU_CRUX_RENDER_VIEW_CONTEXT_MENU_VIEWS_H_

#include <memory>

#include "chrome/browser/ui/views/renderer_context_menu/render_view_context_menu_views.h"

class CruxRenderViewContextMenuViews : public RenderViewContextMenuViews {
 public:
  ~CruxRenderViewContextMenuViews() override;
  CruxRenderViewContextMenuViews(const CruxRenderViewContextMenuViews&) =
      delete;
  CruxRenderViewContextMenuViews& operator=(
      const CruxRenderViewContextMenuViews&) = delete;

  // Factory function to create an instance.
  static std::unique_ptr<RenderViewContextMenuViews> Create(
      // Non-const reference passed in the parent class upstream
      // NOLINTNEXTLINE(runtime/references)
      content::RenderFrameHost& render_frame_host,
      const content::ContextMenuParams& params,
      bool is_paste_enabled,
      bool is_paste_and_match_style_enabled);

  void Show() override;

 protected:
  // Non-const reference passed in the parent class upstream
  // NOLINTNEXTLINE(runtime/references)
  CruxRenderViewContextMenuViews(content::RenderFrameHost& render_frame_host,
                                  const content::ContextMenuParams& params,
                                  bool is_paste_enabled,
                                  bool is_paste_and_match_style_enabled);
};

#endif  // CRUX_BROWSER_UI_VIEWS_RENDERER_CONTEXT_MENU_CRUX_RENDER_VIEW_CONTEXT_MENU_VIEWS_H_

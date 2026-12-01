/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/renderer_context_menu/crux_render_view_context_menu_views.h"

#include "base/memory/ptr_util.h"

CruxRenderViewContextMenuViews::CruxRenderViewContextMenuViews(
    content::RenderFrameHost& render_frame_host,
    const content::ContextMenuParams& params,
    bool is_paste_enabled,
    bool is_paste_and_match_style_enabled)
    : RenderViewContextMenuViews(render_frame_host,
                                 params,
                                 is_paste_enabled,
                                 is_paste_and_match_style_enabled) {}

CruxRenderViewContextMenuViews::~CruxRenderViewContextMenuViews() = default;

// static
std::unique_ptr<RenderViewContextMenuViews>
CruxRenderViewContextMenuViews::Create(
    content::RenderFrameHost& render_frame_host,
    const content::ContextMenuParams& params,
    bool is_paste_enabled,
    bool is_paste_and_match_style_enabled) {
  // Protected ctor.
  return base::WrapUnique(new CruxRenderViewContextMenuViews(
      render_frame_host, params, is_paste_enabled,
      is_paste_and_match_style_enabled));
}

void CruxRenderViewContextMenuViews::Show() {
  // Removes duplicated separator if any. The duplicated separator may appear
  // in |CruxRenderViewContextMenu::InitMenu| after remove the translate menu
  // item.
  RemoveAdjacentSeparators();
  RenderViewContextMenuViews::Show();
}

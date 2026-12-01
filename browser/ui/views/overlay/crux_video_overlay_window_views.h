/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_OVERLAY_CRUX_VIDEO_OVERLAY_WINDOW_VIEWS_H_
#define CRUX_BROWSER_UI_VIEWS_OVERLAY_CRUX_VIDEO_OVERLAY_WINDOW_VIEWS_H_

#include "base/timer/elapsed_timer.h"
#include "base/timer/timer.h"
#include "build/build_config.h"
#include "chrome/browser/ui/views/overlay/video_overlay_window_views.h"
#include "services/media_session/public/cpp/media_position.h"
#include "ui/views/controls/slider.h"

// This view is a overlay window over PIP window to show controls on top of the
// PIP window. We're restyling upstream's controls and adding some
// functionalities.
class CruxVideoOverlayWindowViews : public VideoOverlayWindowViews {
 public:
  explicit CruxVideoOverlayWindowViews(
      content::VideoPictureInPictureWindowController* controller);
  ~CruxVideoOverlayWindowViews() override;

#if BUILDFLAG(IS_LINUX)
  // views::Widget:
  void Init(views::Widget::InitParams params) override;
#endif  // BUILDFLAG(IS_LINUX)

  // VideoOverlayWindowViews:
  void SetUpViews() override;
  void OnUpdateControlsBounds() override;
  void OnKeyEvent(ui::KeyEvent* event) override;

 private:
  void UpdateControlIcons();
  void LayoutTopControls();
  void LayoutCenterControls();
};

#endif  // CRUX_BROWSER_UI_VIEWS_OVERLAY_CRUX_VIDEO_OVERLAY_WINDOW_VIEWS_H_

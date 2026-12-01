/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_OPAQUE_BROWSER_FRAME_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_OPAQUE_BROWSER_FRAME_VIEW_H_

#include <memory>

#include "base/callback_list.h"
#include "base/scoped_observation.h"
#include "crux/browser/ui/focus_mode/focus_mode_controller.h"
#include "chrome/browser/ui/views/frame/opaque_browser_frame_view.h"
#include "ui/base/metadata/metadata_header_macros.h"

class CruxWindowFrameGraphic;

class CruxOpaqueBrowserFrameView : public OpaqueBrowserFrameView,
                                    public FocusModeController::Observer {
  METADATA_HEADER(CruxOpaqueBrowserFrameView, OpaqueBrowserFrameView)
 public:
  CruxOpaqueBrowserFrameView(BrowserWidget* frame,
                              BrowserView* browser_view,
                              OpaqueBrowserFrameViewLayout* layout);
  ~CruxOpaqueBrowserFrameView() override;

  CruxOpaqueBrowserFrameView(const CruxOpaqueBrowserFrameView&) = delete;
  CruxOpaqueBrowserFrameView& operator=(
      const CruxOpaqueBrowserFrameView&) = delete;

  // OpaqueBrowserFrameView overrides:
  void OnPaint(gfx::Canvas* canvas) override;
  int NonClientHitTest(const gfx::Point& point) override;
  void UpdateCaptionButtonPlaceholderContainerBackground() override;
  void PaintClientEdge(gfx::Canvas* canvas) const override;
  int GetTopInset(bool restored) const override;
  int GetTopAreaHeight() const override;
  void Layout(PassKey) override;

  // FocusModeController::Observer:
  void OnFocusModeToggled(bool enabled) override;

 private:
  bool ShouldShowVerticalTabs() const;
  bool ShouldCaptionButtonsPaintToLayer() const;
  void RefreshCaptionButtonLayers();
  void OnTopOverlayRevealFractionChanged(double reveal_fraction);

  std::unique_ptr<CruxWindowFrameGraphic> frame_graphic_;
  base::ScopedObservation<FocusModeController, FocusModeController::Observer>
      focus_mode_observation_{this};
  base::CallbackListSubscription overlay_reveal_subscription_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_FRAME_CRUX_OPAQUE_BROWSER_FRAME_VIEW_H_

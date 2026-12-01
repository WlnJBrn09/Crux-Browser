// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_HOST_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_HOST_VIEW_H_

#include <memory>
#include <string>

#include "base/timer/timer.h"
#include "crux/browser/ui/views/crux_help_bubble/crux_help_bubble_delegate_view.h"
#include "ui/views/interaction/element_tracker_views.h"
#include "ui/views/view.h"
#include "ui/views/widget/widget_observer.h"

class CruxHelpBubbleHostView : public views::View,
                                public views::ViewObserver,
                                public views::WidgetObserver {
  METADATA_HEADER(CruxHelpBubbleHostView, views::View)
 public:

  CruxHelpBubbleHostView();
  CruxHelpBubbleHostView(const CruxHelpBubbleHostView&) = delete;
  CruxHelpBubbleHostView& operator=(const CruxHelpBubbleHostView&) = delete;
  ~CruxHelpBubbleHostView() override;

  // Return true when bubble is shown.
  bool Show();
  void Hide();

  // True while the help bubble is open, and not closing.
  bool IsBubbleOpen() const;

  void set_text(const std::string& text) { text_ = text; }
  void set_tracked_element(views::View* element) { tracked_element_ = element; }

 private:
  void UpdatePosition();

  // views::View:
  void OnPaint(gfx::Canvas* canvas) override;

  // views::ViewObserver:
  void OnViewBoundsChanged(views::View* observed_view) override;
  void OnViewIsDeleting(views::View* observed_view) override;
  void OnViewVisibilityChanged(views::View* observed_view,
                               views::View* starting_view,
                               bool visible) override;

  // views::WidgetObserver:
  void OnWidgetBoundsChanged(views::Widget* widget, const gfx::Rect&) override;
  void OnWidgetDestroying(views::Widget* widget) override;
  void OnWidgetActivationChanged(views::Widget* widget, bool active) override;

  void OnTrackedElementActivated(ui::TrackedElement* element);

  std::string text_;
  raw_ptr<views::View> tracked_element_ = nullptr;
  raw_ptr<views::Widget> help_bubble_ = nullptr;

  // Bubble will be closed if user doesn't interact with it for some time.
  base::OneShotTimer bubble_auto_closing_timer_;
  ui::ElementTracker::Subscription activated_subscription_;
  base::ScopedObservation<views::View, views::ViewObserver>
      tracked_view_observation_{this};
  base::ScopedObservation<views::Widget, views::WidgetObserver>
      host_widget_observation_{this};
  base::ScopedObservation<views::Widget, views::WidgetObserver>
      bubble_widget_observation_{this};

  base::WeakPtrFactory<CruxHelpBubbleHostView> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_HELP_BUBBLE_CRUX_HELP_BUBBLE_HOST_VIEW_H_

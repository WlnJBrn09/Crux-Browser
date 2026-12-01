/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_DELEGATE_H_
#define CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_DELEGATE_H_

#include <string>

#include "base/memory/weak_ptr.h"

namespace crux_tooltips {

class CruxTooltipDelegate {
 public:
  virtual ~CruxTooltipDelegate() = default;

  // Called when the tooltip is shown
  virtual void OnTooltipShow(const std::string& tooltip_id) {}

  // Called when the tooltip is closed
  virtual void OnTooltipClose(const std::string& tooltip_id) {}

  // Called when the underlying widget for the tooltip is destroyed
  virtual void OnTooltipWidgetDestroyed(const std::string& tooltip_id) {}

  // Called when the Ok button is pressed
  virtual void OnTooltipOkButtonPressed(const std::string& tooltip_id) {}

  // Called when the Cancel button is pressed
  virtual void OnTooltipCancelButtonPressed(const std::string& tooltip_id) {}

  // Returns a WeakPtr to the implementation instance.
  virtual base::WeakPtr<CruxTooltipDelegate> AsWeakPtr() = 0;
};

}  // namespace crux_tooltips

#endif  // CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_DELEGATE_H_

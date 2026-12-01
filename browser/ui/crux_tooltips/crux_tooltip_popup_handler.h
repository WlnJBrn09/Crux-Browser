/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_POPUP_HANDLER_H_
#define CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_POPUP_HANDLER_H_

#include <memory>
#include <string>

namespace crux_tooltips {

class CruxTooltip;

class CruxTooltipPopupHandler {
 public:
  CruxTooltipPopupHandler();
  ~CruxTooltipPopupHandler();

  CruxTooltipPopupHandler(const CruxTooltipPopupHandler&) = delete;
  CruxTooltipPopupHandler& operator=(const CruxTooltipPopupHandler&) = delete;

  // Show the |tooltip|.
  static void Show(std::unique_ptr<CruxTooltip> tooltip);

  // Close the tooltip with the associated |tooltip_id|.
  static void Close(const std::string& tooltip_id);

  // Destroy the tooltip with the associated |tooltip_id|.
  static void Destroy(const std::string& tooltip_id);
};

}  // namespace crux_tooltips

#endif  // CRUX_BROWSER_UI_CRUX_TOOLTIPS_CRUX_TOOLTIP_POPUP_HANDLER_H_

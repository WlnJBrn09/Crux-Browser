/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_tooltips/crux_tooltip_popup_handler.h"

#include <map>
#include <string>

#include "base/check.h"
#include "crux/browser/ui/crux_tooltips/crux_tooltip.h"
#include "crux/browser/ui/views/crux_tooltips/crux_tooltip_popup.h"

namespace {

// TODO(https://github.com/brave/brave-browser/issues/48713): This is a case of
// `-Wexit-time-destructors` violation and `[[clang::no_destroy]]` has been
// added in the meantime to fix the build error. Remove this attribute and
// provide a proper fix.
[[clang::no_destroy]] std::map<
    std::string,
    crux_tooltips::CruxTooltipPopup* /* NOT OWNED */> tooltip_popups_;

}  // namespace

namespace crux_tooltips {

CruxTooltipPopupHandler::CruxTooltipPopupHandler() = default;

CruxTooltipPopupHandler::~CruxTooltipPopupHandler() = default;

// static
void CruxTooltipPopupHandler::Show(std::unique_ptr<CruxTooltip> tooltip) {
  DCHECK(tooltip);

  const std::string tooltip_id = tooltip->id();
  if (!tooltip_popups_[tooltip_id]) {
    tooltip_popups_[tooltip_id] = new CruxTooltipPopup(std::move(tooltip));
    tooltip_popups_[tooltip_id]->Show();
  }
}

// static
void CruxTooltipPopupHandler::Close(const std::string& tooltip_id) {
  DCHECK(!tooltip_id.empty());

  if (!tooltip_popups_[tooltip_id]) {
    return;
  }

  tooltip_popups_[tooltip_id]->Close();
}

// static
void CruxTooltipPopupHandler::Destroy(const std::string& tooltip_id) {
  DCHECK(!tooltip_id.empty());

  // Note: The pointed-to CruxTooltipPopup members are deallocated by their
  // containing Widgets
  tooltip_popups_.erase(tooltip_id);
}

}  // namespace crux_tooltips

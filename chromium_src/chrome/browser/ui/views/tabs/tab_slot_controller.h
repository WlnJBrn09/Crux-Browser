/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_TAB_SLOT_CONTROLLER_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_TAB_SLOT_CONTROLLER_H_

#include "crux/browser/ui/views/tabs/accent_color/crux_tab_accent_types.h"
#include "ui/base/models/image_model.h"

// Defined in crux/browser/ui/tabs/crux_tab_prefs.h, which this header's
// target doesn't depend on. A value-initialized TabMinWidthMode is kDefault.
namespace crux_tabs {
enum class TabMinWidthMode;
}  // namespace crux_tabs

namespace tabs {
class TreeTabNode;
}  // namespace tabs

namespace tree_tab {
class TreeTabNodeId;
}  // namespace tree_tab

#include <chrome/browser/ui/views/tabs/tab_slot_controller.h>  // IWYU pragma: export

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_TAB_SLOT_CONTROLLER_H_

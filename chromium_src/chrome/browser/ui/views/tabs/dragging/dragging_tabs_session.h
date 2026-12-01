/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_DRAGGING_DRAGGING_TABS_SESSION_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_DRAGGING_DRAGGING_TABS_SESSION_H_

// In order to replace DraggingTabsSession with ours easily, upstream's
// implementation is renamed to DraggingTabsSession_ChromiumImpl (see
// rewrite/chrome/browser/ui/views/tabs/dragging/dragging_tabs_session.h.yaml).
// Ours is in
// crux/browser/ui/views/tabs/dragging_tabs_session.h and the file will be
// included at the end of this file.
class DraggingTabsSession;
using DraggingTabsSessionCrux = DraggingTabsSession;

#include <chrome/browser/ui/views/tabs/dragging/dragging_tabs_session.h>  // IWYU pragma: export

#include "crux/browser/ui/views/tabs/dragging/dragging_tabs_session.h"

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_VIEWS_TABS_DRAGGING_DRAGGING_TABS_SESSION_H_

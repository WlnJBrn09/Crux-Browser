// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_WEBUI_SEARCHBOX_REALBOX_HANDLER_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_WEBUI_SEARCHBOX_REALBOX_HANDLER_H_

#include "components/omnibox/browser/searchbox.mojom.h"

#define UpdateSelection(...)    \
  UpdateSelection(__VA_ARGS__); \
  friend class CruxRealboxHandlerTest

#include <chrome/browser/ui/webui/searchbox/realbox_handler.h>  // IWYU pragma: export

#undef UpdateSelection

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_UI_WEBUI_SEARCHBOX_REALBOX_HANDLER_H_

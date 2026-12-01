/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_tab_strip_model_delegate.h"
#include "crux/browser/ui/tabs/crux_tab_strip_model.h"
#include "crux/browser/ui/tabs/public/closing_last_tab_controller.h"
#include "crux/browser/ui/tabs/public/shared_pinned_tab_utils.h"
#include "chrome/browser/ui/browser_command_controller.h"

#include <chrome/browser/ui/browser.cc>

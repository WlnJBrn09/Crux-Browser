/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/constants/webui_url_constants.h"

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "chrome/common/webui_url_constants.h"
#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#endif

#include <chrome/common/webui_url_constants.cc>

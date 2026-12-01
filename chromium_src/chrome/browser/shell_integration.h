/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CHROME_BROWSER_SHELL_INTEGRATION_H_
#define CRUX_CHROMIUM_SRC_CHROME_BROWSER_SHELL_INTEGRATION_H_

#define CRUX_DEFAULT_BROWSER_WORKER_H friend class CruxDefaultBrowserWorker;

#include <chrome/browser/shell_integration.h>  // IWYU pragma: export

#undef CRUX_DEFAULT_BROWSER_WORKER_H

#endif  // CRUX_CHROMIUM_SRC_CHROME_BROWSER_SHELL_INTEGRATION_H_

/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/test/base/chrome_test_launcher.h"

#include "crux/app/crux_main_delegate.h"
#include "crux/renderer/crux_content_renderer_client.h"
#include "crux/utility/crux_content_utility_client.h"

#define ChromeContentRendererClient CruxContentRendererClient
#define ChromeContentUtilityClient CruxContentUtilityClient
#define ChromeMainDelegate CruxMainDelegate
#include <chrome/test/base/chrome_test_launcher.cc>
#undef ChromeMainDelegate
#undef ChromeContentUtilityClient
#undef ChromeContentRendererClient

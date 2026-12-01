/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#if defined(OFFICIAL_BUILD)
#define CRUX_CRASH_REPORTER_CLIENT_GET_UPLOAD_URL \
  return "https://cr.brave.com";
#else
#define CRUX_CRASH_REPORTER_CLIENT_GET_UPLOAD_URL return std::string();
#endif

#include <components/crash/core/app/crash_reporter_client.cc>
#undef CRUX_CRASH_REPORTER_CLIENT_GET_UPLOAD_URL

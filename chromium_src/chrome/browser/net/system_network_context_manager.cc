/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/services/network/public/cpp/system_request_handler.h"

#define CRUX_CREATE_LOADER_AND_START                                  \
  network::SystemRequestHandler::GetInstance()->OnBeforeSystemRequest( \
      url_request)

#include <chrome/browser/net/system_network_context_manager.cc>

#undef CRUX_CREATE_LOADER_AND_START

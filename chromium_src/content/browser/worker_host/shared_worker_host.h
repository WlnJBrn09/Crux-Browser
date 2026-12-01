/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_CONTENT_BROWSER_WORKER_HOST_SHARED_WORKER_HOST_H_
#define CRUX_CHROMIUM_SRC_CONTENT_BROWSER_WORKER_HOST_SHARED_WORKER_HOST_H_

#include "crux/components/crux_shields/core/common/shields_settings.mojom.h"

#define CreateNetworkFactoryParamsForSubresources                        \
  UnusedFunction();                                                      \
  void GetCruxShieldsSettings(                                          \
      const GURL& url,                                                   \
      base::OnceCallback<void(crux_shields::mojom::ShieldsSettingsPtr)> \
          callback);                                                     \
  network::mojom::URLLoaderFactoryParamsPtr                              \
      CreateNetworkFactoryParamsForSubresources

#include <content/browser/worker_host/shared_worker_host.h>  // IWYU pragma: export

#undef CreateNetworkFactoryParamsForSubresources

#endif  // CRUX_CHROMIUM_SRC_CONTENT_BROWSER_WORKER_HOST_SHARED_WORKER_HOST_H_

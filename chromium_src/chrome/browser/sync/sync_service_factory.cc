/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/sync/crux_sync_service_impl_delegate.h"
#include "crux/components/sync/service/crux_sync_service_impl.h"
#include "chrome/browser/history/history_service_factory.h"
#include "chrome/browser/sync/device_info_sync_service_factory.h"

#define CRUX_BUILD_SERVICE_INSTANCE_FOR                        \
  std::make_unique<syncer::CruxSyncServiceImpl>(               \
      std::move(init_params),                                   \
      std::make_unique<syncer::CruxSyncServiceImplDelegate>(   \
          DeviceInfoSyncServiceFactory::GetForProfile(profile), \
          HistoryServiceFactory::GetForProfile(                 \
              profile, ServiceAccessType::IMPLICIT_ACCESS)),    \
      g_browser_process->os_crypt_async());

#include <chrome/browser/sync/sync_service_factory.cc>

#undef CRUX_BUILD_SERVICE_INSTANCE_FOR

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/components/sync/service/crux_sync_service_impl.h"

// IsSetupInProgress isn't accurate in crux sync flow especially for the first
// time setup, we rely on it to display setup dialog
#define CRUX_GET_SYNC_STATUS_DICTIONARY                                       \
  sync_status.Set(                                                             \
      "firstSetupInProgress",                                                  \
      service && !disallowed_by_policy &&                                      \
          !service->GetUserSettings()->IsInitialSyncFeatureSetupComplete());   \
  {                                                                            \
    syncer::CruxSyncServiceImpl* crux_sync_service =                         \
        static_cast<syncer::CruxSyncServiceImpl*>(service);                   \
    using GetSeedStatusEnum = syncer::CruxSyncServiceImpl::GetSeedStatusEnum; \
    if (crux_sync_service) {                                                  \
      auto seed = crux_sync_service->GetSeed();                               \
      sync_status.Set("hasSyncWordsDecryptionError",                           \
                      !seed.has_value() &&                                     \
                          seed.error() == GetSeedStatusEnum::kDecryptFailed);  \
      sync_status.Set("isOsEncryptionAvailable",                               \
                      crux_sync_service->IsEncryptionAvailable());            \
    }                                                                          \
  }

#include <chrome/browser/ui/webui/settings/people_handler.cc>
#undef CRUX_GET_SYNC_STATUS_DICTIONARY

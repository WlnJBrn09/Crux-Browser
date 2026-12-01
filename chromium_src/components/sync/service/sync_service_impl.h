/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_CHROMIUM_SRC_COMPONENTS_SYNC_SERVICE_SYNC_SERVICE_IMPL_H_
#define CRUX_CHROMIUM_SRC_COMPONENTS_SYNC_SERVICE_SYNC_SERVICE_IMPL_H_

#include "base/gtest_prod_util.h"
#include "components/signin/public/identity_manager/identity_manager.h"
#include "components/sync/engine/sync_engine_host.h"
#include "components/sync/service/sync_service.h"

#define CRUX_SYNC_SERVICE_IMPL_H_                                             \
 private:                                                                      \
  friend class CruxSyncServiceImpl;                                           \
  friend class CruxSyncServiceImplTest;                                       \
  FRIEND_TEST_ALL_PREFIXES(CruxSyncServiceImplTest, OnSelfDeviceInfoDeleted); \
  FRIEND_TEST_ALL_PREFIXES(CruxSyncServiceImplTest,                           \
                           PermanentlyDeleteAccount);                          \
  FRIEND_TEST_ALL_PREFIXES(CruxSyncServiceImplTest,                           \
                           OnAccountDeleted_FailureAndRetry);                  \
  FRIEND_TEST_ALL_PREFIXES(CruxSyncServiceImplTest, JoinDeletedChain);        \
  FRIEND_TEST_ALL_PREFIXES(CruxSyncServiceImplTest,                           \
                           ForcedSetDecryptionPassphrase);                     \
  FRIEND_TEST_ALL_PREFIXES(                                                    \
      CruxSyncServiceImplTest,                                                \
      StopAndClearWithNotSignedInDoNotWipePrefsWhenIsInitializing);            \
  FRIEND_TEST_ALL_PREFIXES(                                                    \
      CruxSyncServiceImplTest,                                                \
      StopAndClearWithoutNotSignedInDoesWipePrefsWhenIsInitializing);

#define GetUserActionableError(...)                       \
  GetUserActionableError_ChromiumImpl(__VA_ARGS__) const; \
  UserActionableError GetUserActionableError(__VA_ARGS__)

// Forcing this include before define virtual to avoid error of
// "duplicate 'virtual' declaration specifier" at SyncEngine's
// 'virtual void Initialize(InitParams params) = 0'
// This also resolves confusion with existing 'Initialize' methods in
//   third_party/protobuf/src/google/protobuf/map_type_handler.h,
//   third_party/protobuf/src/google/protobuf/map_entry_lite.h
#include "components/sync/engine/sync_engine.h"
#define Initialize virtual Initialize
#define ResetEngine virtual ResetEngine
#define StopAndClear virtual StopAndClear

#include <components/sync/service/sync_service_impl.h>  // IWYU pragma: export

#undef GetUserActionableError
#undef ResetEngine
#undef Initialize
#undef StopAndClear

#undef CRUX_SYNC_SERVICE_IMPL_H_

#endif  // CRUX_CHROMIUM_SRC_COMPONENTS_SYNC_SERVICE_SYNC_SERVICE_IMPL_H_

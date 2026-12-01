/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SYNC_ENGINE_CRUX_SYNC_SERVER_COMMANDS_H_
#define CRUX_COMPONENTS_SYNC_ENGINE_CRUX_SYNC_SERVER_COMMANDS_H_

#include "base/functional/callback_forward.h"
#include "components/sync/engine/sync_protocol_error.h"

namespace syncer {

class SyncCycle;
struct SyncProtocolError;

class CruxSyncServerCommands {
 public:
  CruxSyncServerCommands(const CruxSyncServerCommands&) = delete;
  CruxSyncServerCommands& operator=(const CruxSyncServerCommands&) = delete;

  static void PermanentlyDeleteAccount(
      SyncCycle* cycle,
      base::OnceCallback<void(const SyncProtocolError&)> callback);

 private:
  CruxSyncServerCommands() = default;
};

}  // namespace syncer

#endif  // CRUX_COMPONENTS_SYNC_ENGINE_CRUX_SYNC_SERVER_COMMANDS_H_

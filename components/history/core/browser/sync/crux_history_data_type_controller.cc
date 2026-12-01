/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/history/core/browser/sync/crux_history_data_type_controller.h"

namespace history {

CruxHistoryDataTypeController::CruxHistoryDataTypeController(
    syncer::SyncService* sync_service,
    HistoryService* history_service,
    PrefService* pref_service)
    : HistoryDataTypeController(sync_service, history_service, pref_service) {}

CruxHistoryDataTypeController::~CruxHistoryDataTypeController() = default;

syncer::DataTypeController::PreconditionState
CruxHistoryDataTypeController::GetPreconditionState(
    const PreconditionContext& context) const {
  return PreconditionState::kPreconditionsMet;
}

}  // namespace history

/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_H_
#define CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_H_

#include "base/memory/raw_ptr.h"
#include "base/scoped_multi_source_observation.h"
#include "components/keyed_service/core/keyed_service.h"
#include "components/sync/service/sync_service.h"
#include "components/sync/service/sync_service_observer.h"

class Profile;

namespace syncer {
class SyncService;
class SyncServiceObserver;
}  // namespace syncer

class CruxSyncAlertsService : public KeyedService,
                               public syncer::SyncServiceObserver {
 public:
  explicit CruxSyncAlertsService(Profile* profile);
  CruxSyncAlertsService(const CruxSyncAlertsService&) = delete;
  CruxSyncAlertsService& operator=(const CruxSyncAlertsService&) = delete;
  ~CruxSyncAlertsService() override;

 private:
  // syncer::SyncServiceObserver implementation.
  void OnStateChanged(syncer::SyncService* service) override;
  void OnSyncShutdown(syncer::SyncService* sync) override;

  void ShowInfobar();
  void ShowSyncCannotRunInfobar();

  raw_ptr<Profile> profile_ = nullptr;
  base::ScopedMultiSourceObservation<syncer::SyncService,
                                     syncer::SyncServiceObserver>
      sync_service_observer_{this};
  base::WeakPtrFactory<CruxSyncAlertsService> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_SYNC_CRUX_SYNC_ALERTS_SERVICE_H_

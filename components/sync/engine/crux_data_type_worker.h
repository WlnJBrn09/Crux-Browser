/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_SYNC_ENGINE_CRUX_DATA_TYPE_WORKER_H_
#define CRUX_COMPONENTS_SYNC_ENGINE_CRUX_DATA_TYPE_WORKER_H_

#include "base/feature_list.h"
#include "base/gtest_prod_util.h"
#include "components/sync/base/data_type.h"
#include "components/sync/base/passphrase_enums.h"
#include "components/sync/engine/commit_and_get_updates_types.h"
#include "components/sync/engine/data_type_worker.h"

namespace syncer {

class CancelationSignal;
class Cryptographer;
class NudgeHandler;

namespace features {

BASE_DECLARE_FEATURE(kCruxSyncResetProgressMarker);

}  // namespace features

FORWARD_DECLARE_TEST(CruxDataTypeWorkerTest, ResetProgressMarker);
FORWARD_DECLARE_TEST(CruxDataTypeWorkerTest, ResetProgressMarkerMaxPeriod);
FORWARD_DECLARE_TEST(CruxDataTypeWorkerTest,
                     ResetProgressMarkerDisabledFeature);

class CruxDataTypeWorker : public DataTypeWorker {
 public:
  CruxDataTypeWorker(DataType type,
                      const sync_pb::DataTypeState& initial_state,
                      Cryptographer* cryptographer,
                      bool encryption_enabled,
                      PassphraseType passphrase_type,
                      NudgeHandler* nudge_handler,
                      CancelationSignal* cancelation_signal);
  ~CruxDataTypeWorker() override;
  CruxDataTypeWorker(const CruxDataTypeWorker&) = delete;
  CruxDataTypeWorker& operator=(const CruxDataTypeWorker&) = delete;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxDataTypeWorkerTest, ResetProgressMarker);
  FRIEND_TEST_ALL_PREFIXES(CruxDataTypeWorkerTest,
                           ResetProgressMarkerMaxPeriod);
  FRIEND_TEST_ALL_PREFIXES(CruxDataTypeWorkerTest,
                           ResetProgressMarkerDisabledFeature);

  void OnCommitResponse(
      const CommitResponseDataList& committed_response_list,
      const FailedCommitResponseDataList& error_response_list) override;

  bool IsResetProgressMarkerRequired(
      const FailedCommitResponseDataList& error_response_list);
  void ResetProgressMarker();

  size_t failed_commit_times_ = 0;
  base::Time last_reset_marker_time_;
  static size_t GetFailuresToResetMarkerForTests();
  static base::TimeDelta MinimalTimeBetweenResetForTests();
};

}  // namespace syncer

#endif  // CRUX_COMPONENTS_SYNC_ENGINE_CRUX_DATA_TYPE_WORKER_H_

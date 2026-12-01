/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_QUEUE_QUEUE_ITEM_CONFIRMATION_QUEUE_ITEM_UTIL_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_QUEUE_QUEUE_ITEM_CONFIRMATION_QUEUE_ITEM_UTIL_H_

namespace base {
class TimeDelta;
}  // namespace base

namespace crux_ads {

struct ConfirmationInfo;
struct ConfirmationQueueItemInfo;

base::TimeDelta CalculateDelayBeforeProcessingConfirmationQueueItem(
    const ConfirmationQueueItemInfo& confirmation_queue_item);

class ScopedDelayBeforeProcessingConfirmationQueueItemForTesting final {
 public:
  explicit ScopedDelayBeforeProcessingConfirmationQueueItemForTesting(
      base::TimeDelta delay);

  ScopedDelayBeforeProcessingConfirmationQueueItemForTesting(
      const ScopedDelayBeforeProcessingConfirmationQueueItemForTesting&) =
      delete;
  ScopedDelayBeforeProcessingConfirmationQueueItemForTesting& operator=(
      const ScopedDelayBeforeProcessingConfirmationQueueItemForTesting&) =
      delete;

  ~ScopedDelayBeforeProcessingConfirmationQueueItemForTesting();
};

ConfirmationInfo RebuildConfirmationWithoutDynamicUserData(
    const ConfirmationInfo& confirmation);

ConfirmationInfo RebuildConfirmationDynamicUserData(
    const ConfirmationInfo& confirmation);

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_CONFIRMATIONS_QUEUE_QUEUE_ITEM_CONFIRMATION_QUEUE_ITEM_UTIL_H_

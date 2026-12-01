/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMON_FUNCTIONAL_ONCE_CLOSURE_TASK_QUEUE_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMON_FUNCTIONAL_ONCE_CLOSURE_TASK_QUEUE_H_

#include "base/containers/queue.h"
#include "base/functional/callback.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_ADS));

namespace crux_ads {

class OnceClosureTaskQueue final {
 public:
  OnceClosureTaskQueue();

  OnceClosureTaskQueue(const OnceClosureTaskQueue&) = delete;
  OnceClosureTaskQueue& operator=(const OnceClosureTaskQueue&) = delete;

  ~OnceClosureTaskQueue();

  void Add(base::OnceClosure closure);
  void FlushAndStopQueueing();

  bool should_queue() const { return should_queue_; }

  bool empty() const { return queue_.empty(); }

 private:
  bool should_queue_ = true;
  base::queue<base::OnceClosure> queue_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_PUBLIC_COMMON_FUNCTIONAL_ONCE_CLOSURE_TASK_QUEUE_H_

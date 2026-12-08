/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_mouse/crux_mouse_suspend.h"

#include "base/check_op.h"

namespace crux_mouse {

namespace {
int g_suspend_count = 0;
}  // namespace

ScopedSuspend::ScopedSuspend() {
  ++g_suspend_count;
}

ScopedSuspend::~ScopedSuspend() {
  CHECK_GT(g_suspend_count, 0);
  --g_suspend_count;
}

bool IsSuspended() {
  return g_suspend_count > 0;
}

}  // namespace crux_mouse

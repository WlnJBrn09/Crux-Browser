/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BASE_PROCESS_PROCESS_LAUNCHER_H_
#define CRUX_BASE_PROCESS_PROCESS_LAUNCHER_H_

#include <optional>
#include <string>

#include "base/process/launch.h"
#include "base/process/process.h"

namespace crux {
class ProcessLauncher {
  ProcessLauncher();
  ~ProcessLauncher();

 public:
  /**
   * Launches process in this thread and reads the output.
   * This works like GetAppOutput, but respects provided LaunchOptions.
   */
  static std::optional<std::string> ReadAppOutput(base::CommandLine cmdline,
                                                  base::LaunchOptions options,
                                                  int timeout_sec);
};

}  // namespace crux

#endif  // CRUX_BASE_PROCESS_PROCESS_LAUNCHER_H_

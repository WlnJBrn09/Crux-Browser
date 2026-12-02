// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Implementation lives in Rust (tools/crux_node); this loader re-exports it.
import nativeImport from './crux_build_native.cjs'
import type { ChildProcess } from 'node:child_process'

interface CruxBuildNative {
  killProcessTree(child: ChildProcess | null): void
}

const native = nativeImport as unknown as CruxBuildNative

/**
 * Stop a process and its descendants. On Windows, `child.kill()` often only
 * affects `cmd.exe`; `taskkill /T` tears down the full tree. On POSIX,
 * `pgrep -P` is used to walk descendants before SIGKILL (same idea as `/T`).
 */
export function killProcessTree(child: ChildProcess | null | undefined) {
  native.killProcessTree(child ?? null)
}

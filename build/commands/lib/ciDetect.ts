// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Implementation lives in Rust (tools/crux_node); this loader re-exports it.
import nativeImport from './crux_build_native.cjs'

interface CruxBuildNative {
  isTeamcity(): boolean
  detectCi(env?: NodeJS.ProcessEnv): boolean
  activeAiAgentEnvVars(env?: NodeJS.ProcessEnv): string[]
}

const native = nativeImport as unknown as CruxBuildNative

export const isTeamcity = native.isTeamcity()

export function detectCI(env: NodeJS.ProcessEnv = process.env): boolean {
  return native.detectCi(env)
}

export const isCI = detectCI()

export function activeAiAgentEnvVars(
  env: NodeJS.ProcessEnv = process.env,
): string[] {
  return native.activeAiAgentEnvVars(env)
}

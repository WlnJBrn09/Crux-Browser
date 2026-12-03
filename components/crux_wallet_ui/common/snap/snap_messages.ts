// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// postMessage protocol between the snaps container page (SnapHostBridge) and
// chrome-untrusted://snap-host iframes.

export const SNAP_HOST_ORIGIN = 'chrome-untrusted://snap-host'
export const SNAPS_CONTAINER_ORIGIN = 'chrome://snaps-container'

export const enum SnapCommand {
  ExecuteSnap = 'executeSnap',
}

export const enum SnapMessageType {
  ExecutorReady = 'executorReady',
  ExecuteSnapResult = 'executeSnapResult',
}

export interface ExecuteSnapPayload {
  snapId: string
  sourceCode: string
}

export interface ExecuteSnapCommand {
  type: SnapCommand.ExecuteSnap
  requestId: number
  payload: ExecuteSnapPayload
}

export interface ExecuteSnapResult {
  type: SnapMessageType.ExecuteSnapResult
  requestId: number
  success: boolean
  error: string | null
  result: string | null
}

export interface ExecutorReadyMessage {
  type: SnapMessageType.ExecutorReady
}

export type ParentToExecutorMessage = ExecuteSnapCommand
export type ExecutorToParentMessage = ExecuteSnapResult | ExecutorReadyMessage

export function isExecutorReady(data: unknown): data is ExecutorReadyMessage {
  return (
    typeof data === 'object'
    && data !== null
    && (data as ExecutorReadyMessage).type === SnapMessageType.ExecutorReady
  )
}

export function isExecuteSnapResult(data: unknown): data is ExecuteSnapResult {
  return (
    typeof data === 'object'
    && data !== null
    && (data as ExecuteSnapResult).type === SnapMessageType.ExecuteSnapResult
  )
}

// Snap ids are `npm:<package>` or `local:<url>`; anything else is not a
// snap this host may execute.
const SNAP_ID_PATTERN = /^(npm|local):[^\s]{1,252}$/
// Upper bound on a snap bundle handed to new Function(); real snap bundles
// are well under this, and an unbounded payload is a memory-exhaustion
// vector against the host frame.
const MAX_SNAP_SOURCE_LENGTH = 10 * 1024 * 1024

export function isExecuteSnapCommand(
  data: unknown,
): data is ExecuteSnapCommand {
  if (
    typeof data !== 'object'
    || data === null
    || (data as ExecuteSnapCommand).type !== SnapCommand.ExecuteSnap
    || !Number.isSafeInteger((data as ExecuteSnapCommand).requestId)
    || (data as ExecuteSnapCommand).requestId < 0
  ) {
    return false
  }
  // Validate the command shape because sourceCode is passed to new Function().
  // The host frame is chrome-untrusted with no Mojo or network access, but
  // only well-formed commands for plausibly-installed snaps may reach eval.
  const payload = (data as { payload?: unknown }).payload
  if (typeof payload !== 'object' || payload === null) {
    return false
  }
  const { snapId, sourceCode } = payload as ExecuteSnapPayload
  return (
    typeof snapId === 'string'
    && SNAP_ID_PATTERN.test(snapId)
    && typeof sourceCode === 'string'
    && sourceCode.length > 0
    && sourceCode.length <= MAX_SNAP_SOURCE_LENGTH
  )
}

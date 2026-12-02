// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Implementation lives in Rust (tools/crux_node); this loader re-exports it.
import nativeImport from './crux_build_native.cjs'
import { type Command } from 'commander'

interface CruxBuildNative {
  collect(value: string, accumulator: string[] | undefined): string[]
  parseInteger(string: string): number
  parseBoolean(value: string): boolean
  getPassthroughArgs(command: unknown): string[]
}

const native = nativeImport as unknown as CruxBuildNative

// Collects values into an array.
export function collect(
  value: string,
  accumulator: string[] | undefined,
): string[] {
  return native.collect(value, accumulator)
}

// Use this wrapper function instead of JavaScript's parseInt() with option()
// when defining integer optional parameters, or the default value might get
// passed as well into the radix parameter of parseInt(), causing wrong results.
export function parseInteger(string: string): number {
  return native.parseInteger(string)
}

// Parses a boolean value from a string.
export function parseBoolean(value: string): boolean {
  return native.parseBoolean(value)
}

// Returns argv tokens that were not consumed as declared command arguments.
export function getPassthroughArgs(
  command: Command<any[], any, any>,
): string[] {
  return native.getPassthroughArgs(command)
}

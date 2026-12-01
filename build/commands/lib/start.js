// Copyright (c) 2017 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import assert from 'node:assert'
import path from 'node:path'
import fs from 'fs-extra'
import config from './config.ts'
import util from './util.ts'

const start = (
  passthroughArgs,
  buildConfig = config.defaultBuildConfig,
  options,
) => {
  config.buildConfig = buildConfig
  config.update(options)

  let cruxArgs = ['--enable-logging', '--v=' + options.v]
  if (options.vmodule) {
    cruxArgs.push('--vmodule=' + options.vmodule)
  }
  if (options.no_sandbox) {
    cruxArgs.push('--no-sandbox')
  }
  if (options.disable_crux_extension) {
    cruxArgs.push('--disable-crux-extension')
  }
  if (options.disable_crux_rewards_extension) {
    cruxArgs.push('--disable-crux-rewards-extension')
  }
  if (options.disable_pdfjs_extension) {
    cruxArgs.push('--disable-pdfjs-extension')
  }
  if (options.ui_mode) {
    cruxArgs.push(`--ui-mode=${options.ui_mode}`)
  }
  if (!options.enable_crux_update) {
    // This only has meaning with MacOS and official build.
    cruxArgs.push('--disable-crux-update')
  }
  if (options.disable_doh) {
    cruxArgs.push('--disable-doh')
  }
  if (options.single_process) {
    cruxArgs.push('--single-process')
  }
  if (options.show_component_extensions) {
    cruxArgs.push('--show-component-extension-options')
  }
  if (options.rewards) {
    cruxArgs.push(`--rewards=${options.rewards}`)
  }
  if (options.crux_ads_testing) {
    cruxArgs.push('--crux-ads-testing')
  }
  if (options.crux_ads_debug) {
    cruxArgs.push('--crux-ads-debug')
  }
  if (options.crux_ads_production) {
    cruxArgs.push('--crux-ads-production')
  }
  if (options.crux_ads_staging) {
    cruxArgs.push('--crux-ads-staging')
  }

  if (process.platform === 'darwin') {
    // Disable 'accept incoming network connections' and 'keychain access'
    // dialogs in MacOS. See //docs/mac_build_instructions.md for details.
    if (!options.use_real_keychain) {
      cruxArgs.push('--use-mock-keychain')
    }
    if (!passthroughArgs.some((s) => s.startsWith('--disable-features'))) {
      cruxArgs.push('--disable-features=DialMediaRouteProvider')
    }
  }

  // Remove -C and path if present because it is just specifying the location
  // of the Crux executable and is not a Crux command line option
  const index = passthroughArgs.indexOf('-C')
  if (index > -1) {
    passthroughArgs.splice(index, 2)
  }

  cruxArgs = cruxArgs.concat(passthroughArgs)

  let userDataDir
  if (options.user_data_dir_name) {
    if (process.platform === 'darwin') {
      assert(process.env.HOME, 'HOME not set')
      userDataDir = path.join(
        process.env.HOME,
        'Library',
        'Application\\ Support',
        'CruxSoftware',
        options.user_data_dir_name,
      )
    } else if (process.platform === 'win32') {
      assert(process.env.LocalAppData, 'LocalAppData not set')
      userDataDir = path.join(
        process.env.LocalAppData,
        'CruxSoftware',
        options.user_data_dir_name,
      )
    } else {
      assert(process.env.HOME, 'HOME not set')
      userDataDir = path.join(
        process.env.HOME,
        '.config',
        'CruxSoftware',
        options.user_data_dir_name,
      )
    }
    cruxArgs.push('--user-data-dir=' + userDataDir)
  }

  /** @type {import('./util.ts').RunOptions} */
  let cmdOptions = {
    stdio: 'inherit',
    timeout: undefined,
    continueOnFail: false,
    shell: process.platform === 'darwin',
    killSignal: 'SIGTERM',
  }

  let outputPath = options.output_path
  if (!outputPath) {
    outputPath = path.join(config.outputDir, 'crux')
    if (process.platform === 'win32') {
      outputPath = outputPath + '.exe'
    } else if (process.platform === 'darwin') {
      outputPath = fs
        .readFileSync(outputPath + '_helper')
        .toString()
        .trim()
    }
  }
  util.run(outputPath, cruxArgs, cmdOptions)
}

export default start

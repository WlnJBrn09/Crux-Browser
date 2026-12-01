// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { sendWithPromise } from 'chrome://resources/js/cr.js';

export interface BridgesConfig {
  use_bridges: number
  use_builtin_bridges: number
  requested_bridges: string[]
  provided_bridges: string[]
}

export interface BridgesCaptcha {
  captcha: string
}

export interface BridgesCaptchaResponse {
  bridges: Object[]
}

export interface CruxTorBrowserProxy {
  getBridgesConfig: () => Promise<BridgesConfig>
  // Rejects with the first bridge line Tor cannot use, in which case nothing
  // was stored.
  setBridgesConfig: (config: BridgesConfig) => Promise<void>
  requestBridgesCaptcha: () => Promise<BridgesCaptcha>
  resolveBridgesCaptcha: (captcha: string) => Promise<BridgesCaptchaResponse>
  setTorEnabled: (value: boolean) => void
  isTorEnabled: () => Promise<boolean>
  isTorManaged: () => Promise<boolean>
  isSnowflakeExtensionAllowed: () => Promise<boolean>
  isSnowflakeExtensionEnabled: () => Promise<boolean>
  enableSnowflakeExtension: (enable: boolean) => Promise<boolean>
}

export class CruxTorBrowserProxyImpl implements CruxTorBrowserProxy {
  static getInstance() {
    return instance || (instance = new CruxTorBrowserProxyImpl());
  }

  getBridgesConfig() {
    return sendWithPromise<BridgesConfig>('crux_tor.getBridgesConfig')
  }

  setBridgesConfig(config: BridgesConfig) {
    return sendWithPromise<void>('crux_tor.setBridgesConfig', config)
  }

  requestBridgesCaptcha() {
    return sendWithPromise<BridgesCaptcha>('crux_tor.requestBridgesCaptcha')
  }

  resolveBridgesCaptcha(captcha: string) {
    return sendWithPromise<BridgesCaptchaResponse>(
      'crux_tor.resolveBridgesCaptcha', captcha)
  }

  setTorEnabled(value: boolean) {
    chrome.send('crux_tor.setTorEnabled', [value])
  }

  isTorEnabled() {
    return sendWithPromise<boolean>('crux_tor.isTorEnabled')
  }

  isTorManaged() {
    return sendWithPromise<boolean>('crux_tor.isTorManaged')
  }

  isSnowflakeExtensionAllowed() {
    return sendWithPromise<boolean>('crux_tor.isSnowflakeExtensionAllowed')
  }

  isSnowflakeExtensionEnabled() {
    return sendWithPromise<boolean>('crux_tor.isSnowflakeExtensionEnabled')
  }

  enableSnowflakeExtension(enable: boolean) {
    return sendWithPromise<boolean>('crux_tor.enableSnowflakeExtension', enable)
  }
}

let instance: CruxTorBrowserProxy|null = null

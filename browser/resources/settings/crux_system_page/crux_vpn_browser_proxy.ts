// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import {sendWithPromise} from 'chrome://resources/js/cr.js';

export interface CruxVPNBrowserProxy {
  isWireguardServiceInstalled(): Promise<boolean>;
  isCruxVpnConnected(): Promise<boolean>;
  showInSystemTray(): Promise<boolean>;
  setShowInSystemTray: (value: boolean) => void
}

export class CruxVPNBrowserProxyImpl implements CruxVPNBrowserProxy {
  isWireguardServiceInstalled () {
    return sendWithPromise<boolean>('isWireguardServiceInstalled');
  }

  isCruxVpnConnected () {
    return sendWithPromise<boolean>('isCruxVpnConnected');
  }

  showInSystemTray () {
    return sendWithPromise<boolean>('showInSystemTray');
  }

  setShowInSystemTray (value: boolean) {
    chrome.send('setShowInSystemTray', [value])
  }

  static getInstance(): CruxVPNBrowserProxy {
    return instance || (instance = new CruxVPNBrowserProxyImpl())
  }
}

let instance: CruxVPNBrowserProxy|null = null

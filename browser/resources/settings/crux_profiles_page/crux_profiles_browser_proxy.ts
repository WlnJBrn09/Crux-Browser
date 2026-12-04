// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

export interface CruxProfilesBrowserProxy {
  openProfilePicker(): void
  addProfile(): void
}

export class CruxProfilesBrowserProxyImpl implements CruxProfilesBrowserProxy {
  openProfilePicker() {
    chrome.send('openProfilePicker')
  }

  addProfile() {
    chrome.send('addProfile')
  }

  static getInstance(): CruxProfilesBrowserProxy {
    return instance || (instance = new CruxProfilesBrowserProxyImpl())
  }

  static setInstance(obj: CruxProfilesBrowserProxy) {
    instance = obj
  }
}

let instance: CruxProfilesBrowserProxy|null = null

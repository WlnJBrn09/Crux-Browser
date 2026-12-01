/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

 import {sendWithPromise} from 'chrome://resources/js/cr.js'

 export interface CruxClearBrowsingDataDialogBrowserProxy {
  getCruxRewardsEnabled: () => Promise<boolean>
  clearCruxAdsData: () => Promise<boolean>
 }

 export class CruxClearBrowsingDataDialogBrowserProxyImpl
    implements CruxClearBrowsingDataDialogBrowserProxy {

   getCruxRewardsEnabled() {
    return sendWithPromise<boolean>('getCruxRewardsEnabled')
  }

  clearCruxAdsData() {
    return sendWithPromise<boolean>('clearCruxAdsData')
  }

  static getInstance(): CruxClearBrowsingDataDialogBrowserProxyImpl {
    return instance ||
        (instance = new CruxClearBrowsingDataDialogBrowserProxyImpl())
  }
}

let instance: CruxClearBrowsingDataDialogBrowserProxyImpl|null = null

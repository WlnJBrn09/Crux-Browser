// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import {SyncStatus} from '/shared/settings/people_page/sync_browser_proxy.js';
import {sendWithPromise} from 'chrome://resources/js/cr.js';

export type CruxDeviceInfo = {
  name: string
  guid: string
  id: string
  os: string
  type: string
  chromeVersion: string
  lastUpdatedTimestamp: number
  supportsSelfDelete: boolean
  isCurrentDevice: boolean
  hasSharingInfo: boolean
}

export interface CruxSyncStatus extends SyncStatus {
  hasSyncWordsDecryptionError: boolean
  isOsEncryptionAvailable: boolean
}

export class CruxSyncBrowserProxy {
  getSyncCode(): Promise<string> {
    return sendWithPromise('SyncSetupGetSyncCode');
  }

  getPureSyncCode(): Promise<string> {
    return sendWithPromise('SyncSetupGetPureSyncCode');
  }

  getQRCode(syncCode: string): Promise<string> {
    return sendWithPromise('SyncGetQRCode', syncCode);
  }

  copySyncCodeToClipboard(syncCode: string): Promise<boolean> {
    return sendWithPromise('SyncCopySyncCodeToClipboard', syncCode);
  }

  getDeviceList(): Promise<CruxDeviceInfo[]> {
    return sendWithPromise('SyncGetDeviceList');
  }

  setSyncCode(syncCode: string): Promise<boolean> {
    return sendWithPromise('SyncSetupSetSyncCode', syncCode);
  }

  resetSyncChain(): Promise<boolean> {
    return sendWithPromise('SyncSetupReset');
  }

  deleteDevice(deviceId: string): Promise<boolean> {
    return sendWithPromise('SyncDeleteDevice', deviceId);
  }

  getSyncStatus(): Promise<CruxSyncStatus> {
    return sendWithPromise('SyncSetupGetSyncStatus');
  }

  permanentlyDeleteSyncAccount(): Promise<boolean> {
    return sendWithPromise('SyncPermanentlyDeleteAccount');
  }

  getWordsCount(syncCode: string): Promise<number> {
    return sendWithPromise('SyncGetWordsCount', syncCode);
  }
  static getInstance() {
    return instance || (instance = new CruxSyncBrowserProxy())
  }
}

let instance: CruxSyncBrowserProxy|null = null

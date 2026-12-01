// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

/* global $Object */

import EventEmitter from 'events'
;(function () {
  if (!window.cruxEthereum) {
    return
  }
  var CruxWeb3ProviderEventEmitter = new EventEmitter()
  $Object.defineProperties(window.cruxEthereum, {
    on: {
      value: CruxWeb3ProviderEventEmitter.on,
      writable: false,
      configurable: true,
    },
    emit: {
      value: CruxWeb3ProviderEventEmitter.emit,
      writable: false,
      configurable: true,
    },
    removeListener: {
      value: CruxWeb3ProviderEventEmitter.removeListener,
      writable: false,
      configurable: true,
    },
    removeAllListeners: {
      value: CruxWeb3ProviderEventEmitter.removeAllListeners,
      writable: false,
      configurable: true,
    },
  })
})()

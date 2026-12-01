// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { ExtensionsItemElement } from './item-chromium.js'

import { loadTimeData } from '//resources/js/load_time_data.js'

declare module './item-chromium.js' {
  interface ExtensionsItemElement {
    isCruxHosted_: (extensionId: string) => boolean
    isFlaggedBySocket_: (blocklistText?: string) => boolean
  }
}

ExtensionsItemElement.prototype.isCruxHosted_ = (extensionId: string) => {
  return loadTimeData.getString('cruxHostedExtensions').includes(extensionId)
}

ExtensionsItemElement.prototype.isFlaggedBySocket_ = (
  blocklistText?: string,
) => {
  return blocklistText === loadTimeData.getString('cruxBlocklistedMalwareSocket')
}

export * from './item-chromium.js'

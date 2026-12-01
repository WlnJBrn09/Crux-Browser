// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import * as CruxShields from 'gen/crux/components/crux_shields/core/common/crux_shields_panel.mojom.m.js'
// Provide access to all the generated types
export * from 'gen/crux/components/crux_shields/core/common/crux_shields_panel.mojom.m.js'
export * from 'gen/crux/components/crux_shields/core/common/shields_settings.mojom.m.js'

interface API {
  panelHandler: CruxShields.PanelHandlerRemote
  dataHandler: CruxShields.DataHandlerRemote
}

let panelBrowserAPIInstance: API
class PanelBrowserAPI implements API {
  panelHandler = new CruxShields.PanelHandlerRemote()
  dataHandler = new CruxShields.DataHandlerRemote()

  constructor () {
    const factory = CruxShields.PanelHandlerFactory.getRemote()
    factory.createPanelHandler(
      this.panelHandler.$.bindNewPipeAndPassReceiver(),
      this.dataHandler.$.bindNewPipeAndPassReceiver()
    )
  }
}

export default function getPanelBrowserAPI () {
  if (!panelBrowserAPIInstance) {
    panelBrowserAPIInstance = new PanelBrowserAPI()
  }
  return panelBrowserAPIInstance
}

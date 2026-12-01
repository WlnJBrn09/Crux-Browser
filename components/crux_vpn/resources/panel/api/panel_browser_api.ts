// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import * as CruxVPN from 'gen/crux/components/crux_vpn/common/mojom/crux_vpn.mojom.m.js'
// Provide access to all the generated types
export * from 'gen/crux/components/crux_vpn/common/mojom/crux_vpn.mojom.m.js'

export type SupportData = CruxVPN.ServiceHandler_GetSupportData_ResponseParams

interface API {
  pageCallbackRouter: CruxVPN.PageInterface
  panelHandler: CruxVPN.PanelHandlerInterface
  serviceHandler: CruxVPN.ServiceHandlerInterface
}

let panelBrowserAPIInstance: API
class PanelBrowserAPI implements API {
  pageCallbackRouter = new CruxVPN.PageCallbackRouter()
  panelHandler = new CruxVPN.PanelHandlerRemote()
  serviceHandler = new CruxVPN.ServiceHandlerRemote()

  constructor () {
    const factory = CruxVPN.PanelHandlerFactory.getRemote()
    factory.createPanelHandler(
      this.pageCallbackRouter.$.bindNewPipeAndPassRemote(),
      this.panelHandler.$.bindNewPipeAndPassReceiver(),
      this.serviceHandler.$.bindNewPipeAndPassReceiver()
    )
  }
}

export default function getPanelBrowserAPI () {
  if (!panelBrowserAPIInstance) {
    panelBrowserAPIInstance = new PanelBrowserAPI()
  }
  return panelBrowserAPIInstance
}

export function setPanelBrowserApiForTesting (api: API) {
  panelBrowserAPIInstance = api
}

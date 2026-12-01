/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import * as CruxPrivateNewTab from 'gen/crux/components/crux_private_new_tab_ui/common/crux_private_new_tab.mojom.m.js'

// Provide access to all the generated types
export * from 'gen/crux/components/crux_private_new_tab_ui/common/crux_private_new_tab.mojom.m.js'

interface API {
  pageHandler: CruxPrivateNewTab.PageHandlerRemote
  callbackRouter: CruxPrivateNewTab.PrivateTabPageCallbackRouter
}

let apiInstance: API

class PageHandlerAPI implements API {
  pageHandler: CruxPrivateNewTab.PageHandlerRemote
  callbackRouter: CruxPrivateNewTab.PrivateTabPageCallbackRouter

  constructor () {
    this.pageHandler = CruxPrivateNewTab.PageHandler.getRemote()
    this.callbackRouter = new CruxPrivateNewTab.PrivateTabPageCallbackRouter()
    this.pageHandler.setClientPage(this.callbackRouter.$.bindNewPipeAndPassRemote())
  }
}

export default function getPageHandlerInstance () {
  if (!apiInstance) {
    apiInstance = new PageHandlerAPI()
  }
  return apiInstance
}

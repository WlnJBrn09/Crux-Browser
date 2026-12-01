/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import {
  Authentication,
  AuthenticationObserverCallbackRouter,
  AuthenticationRemote,
  DialogOpener,
  DialogOpenerRemote,
} from './crux_account.mojom-webui.js'

export interface CruxAccountRowBrowserProxy {
  authentication: AuthenticationRemote
  authenticationObserverCallbackRouter: AuthenticationObserverCallbackRouter
  dialogOpener: DialogOpenerRemote
}

export class CruxAccountRowBrowserProxyImpl
  implements CruxAccountRowBrowserProxy
{
  authentication: AuthenticationRemote
  authenticationObserverCallbackRouter: AuthenticationObserverCallbackRouter
  dialogOpener: DialogOpenerRemote

  constructor() {
    this.authentication = Authentication.getRemote()
    this.authenticationObserverCallbackRouter =
      new AuthenticationObserverCallbackRouter()
    this.dialogOpener = DialogOpener.getRemote()

    this.authentication.addObserver(
      this.authenticationObserverCallbackRouter.$.bindNewPipeAndPassRemote(),
    )
  }
}

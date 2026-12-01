/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { assert } from '//resources/js/assert.js'
import { CrLitElement } from '//resources/lit/v3_0/lit.rollup.js'

import { AccountState } from './crux_account.mojom-webui.js'
import {
  CruxAccountRowBrowserProxy,
  CruxAccountRowBrowserProxyImpl,
} from './crux_account_row_browser_proxy.js'
import { getHtml } from './crux_account_row.html.js'

export class CruxAccountRowElement extends CrLitElement {
  static get is() {
    return 'crux-account-row'
  }

  override render() {
    return getHtml.bind(this)()
  }

  static override get properties() {
    return {
      browserProxy: { type: Object },
      state: { type: Object },
    }
  }

  protected accessor browserProxy!: CruxAccountRowBrowserProxy
  protected accessor state: AccountState | undefined = undefined

  private accountStateListenerId: number | null = null

  override connectedCallback() {
    super.connectedCallback()

    this.browserProxy = new CruxAccountRowBrowserProxyImpl()
    this.accountStateListenerId =
      this.browserProxy.authenticationObserverCallbackRouter.onAccountStateChanged.addListener(
        (state: AccountState) => {
          this.state = state
        },
      )
  }

  override disconnectedCallback() {
    super.disconnectedCallback()

    assert(this.accountStateListenerId)
    this.browserProxy.authenticationObserverCallbackRouter.removeListener(
      this.accountStateListenerId,
    )
    this.browserProxy.authenticationObserverCallbackRouter.$.close()
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'crux-account-row': CruxAccountRowElement
  }
}

customElements.define(CruxAccountRowElement.is, CruxAccountRowElement)

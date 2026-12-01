/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { assert } from '//resources/js/assert.js'
import { loadTimeData } from '//resources/js/load_time_data.js'
import {
  CrLitElement,
  PropertyValues,
} from '//resources/lit/v3_0/lit.rollup.js'

import { AccountState, SettingsPage } from './crux_account.mojom-webui.js'
import { CruxAccountCompactRowBrowserProxy } from './crux_account_compact_row_browser_proxy.js'
import { CruxAccountSettingsStrings } from './crux_components_webui_strings.js'
import { getCss } from './crux_account_compact_row.css.js'
import { getHtml } from './crux_account_compact_row.html.js'

export function isLoggedOutWithoutVerification(
  state: AccountState | null | undefined,
) {
  return !!state?.loggedOut && !state.loggedOut.verification
}

// A row for pages that are not where the account is managed: it only links to
// the account section, which owns the full account UI. Every account state is
// summarized by its description alone.
export class CruxAccountCompactRowElement extends CrLitElement {
  static get is() {
    return 'crux-account-compact-row'
  }

  static override get styles() {
    return getCss()
  }

  override render() {
    return getHtml.bind(this)()
  }

  static override get properties() {
    return {
      actionRequired: { type: Boolean, state: true },
      description: { type: String, state: true },
      page: { type: Number, state: true },
      state: { type: Object, state: true },
    }
  }

  protected accessor actionRequired = false
  protected accessor description = ''
  protected accessor page = SettingsPage.kCruxAccount
  protected accessor state: AccountState | undefined = undefined

  private browserProxy!: CruxAccountCompactRowBrowserProxy
  private accountStateListenerId: number | null = null

  override connectedCallback() {
    super.connectedCallback()

    this.browserProxy = new CruxAccountCompactRowBrowserProxy()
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

  override willUpdate(changedProperties: PropertyValues<this>) {
    super.willUpdate(changedProperties)

    if ((changedProperties as Map<PropertyKey, unknown>).has('state')) {
      this.actionRequired = Boolean(
        this.state?.loggedIn?.verification
          ?? this.state?.loggedOut?.verification,
      )
      this.description = this.getDescription()
      this.page = this.getPage()
    }
  }

  private getPage() {
    // <if expr="not is_android and not is_ios">
    if (isLoggedOutWithoutVerification(this.state)) {
      return SettingsPage.kGetStarted
    }
    // </if>

    return SettingsPage.kCruxAccount
  }

  private getDescription() {
    if (this.state === undefined) {
      return ''
    }

    if (this.actionRequired) {
      return loadTimeData.getString(
        CruxAccountSettingsStrings.SETTINGS_CRUX_ACCOUNT_ACTION_REQUIRED_LABEL,
      )
    }

    return (
      this.state.loggedIn?.email
      ?? loadTimeData.getString(
        CruxAccountSettingsStrings.SETTINGS_CRUX_ACCOUNT_LOGGED_OUT_ROW_TITLE,
      )
    )
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'crux-account-compact-row': CruxAccountCompactRowElement
  }
}

customElements.define(
  CruxAccountCompactRowElement.is,
  CruxAccountCompactRowElement,
)

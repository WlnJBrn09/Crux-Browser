/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { CrLitElement } from '//resources/lit/v3_0/lit.rollup.js'

import {
  CruxAccountBrowserProxy,
  CruxAccountBrowserProxyImpl,
} from './crux_account_browser_proxy.js'
import { getCss } from './crux_account_password_reset_dialog.css.js'
import { getHtml } from './crux_account_password_reset_dialog.html.js'
import { showError } from './crux_account_shared.js'

export class CruxAccountPasswordResetDialogElement extends CrLitElement {
  static get is() {
    return 'crux-account-password-reset-dialog'
  }

  static override get styles() {
    return getCss()
  }

  override render() {
    return getHtml.bind(this)()
  }

  static override get properties() {
    return {
      email: { type: String },
      isEmailValid: { type: Boolean },
      isSubmitting: { type: Boolean, state: true },
    }
  }

  protected async onResetPasswordButtonClicked() {
    if (this.isSubmitting) return
    this.isSubmitting = true

    try {
      await this.browserProxy.authentication.resetPasswordStep1(this.email)
    } catch (e) {
      showError('resetPassword', e)
    }

    this.isSubmitting = false
  }

  private browserProxy: CruxAccountBrowserProxy =
    CruxAccountBrowserProxyImpl.getInstance()

  protected accessor email: string = ''
  protected accessor isEmailValid: boolean = false
  protected accessor isSubmitting: boolean = false
}

declare global {
  interface HTMLElementTagNameMap {
    'crux-account-password-reset-dialog': CruxAccountPasswordResetDialogElement
  }
}

customElements.define(
  CruxAccountPasswordResetDialogElement.is,
  CruxAccountPasswordResetDialogElement,
)

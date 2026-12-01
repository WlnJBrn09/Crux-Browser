/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html, nothing } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_credentials_dialog.js'
import './crux_account_deletion_dialog.js'
import './crux_account_entry_dialog.js'
import './crux_account_otp_dialog.js'
import './crux_account_password_reset_dialog.js'
import './crux_account_sign_in_dialog.js'
import { CruxAccountDialogsElement } from './crux_account_dialogs.js'

export function getHtml(this: CruxAccountDialogsElement) {
  return html`
    ${this.dialog?.type === 'ENTRY'
      ? html`
          <crux-account-entry-dialog
            @create-button-clicked=${() =>
              (this.dialog = { type: 'CREDENTIALS' })}
            @sign-in-button-clicked=${() => (this.dialog = { type: 'SIGN_IN' })}
          >
          </crux-account-entry-dialog>
        `
      : nothing}
    ${this.dialog?.type === 'SIGN_IN'
      ? html`
          <crux-account-sign-in-dialog
            .isCapsLockOn=${this.isCapsLockOn}
            @forgot-password-button-clicked=${() =>
              (this.dialog = { type: 'PASSWORD_RESET' })}
          >
          </crux-account-sign-in-dialog>
        `
      : nothing}
    ${this.dialog?.type === 'PASSWORD_RESET'
      ? html`
          <crux-account-password-reset-dialog>
          </crux-account-password-reset-dialog>
        `
      : nothing}
    ${this.dialog?.type === 'OTP'
      ? html`
          <crux-account-otp-dialog .intent=${this.dialog.intent}>
          </crux-account-otp-dialog>
        `
      : nothing}
    ${this.dialog?.type === 'CREDENTIALS'
      ? html`
          <crux-account-credentials-dialog
            .isCapsLockOn=${this.isCapsLockOn}
            .verification=${this.dialog.verification}
          >
          </crux-account-credentials-dialog>
        `
      : nothing}
    ${this.dialog?.type === 'ACCOUNT_DELETION'
      ? html` <crux-account-deletion-dialog> </crux-account-deletion-dialog> `
      : nothing}
  `
}

/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_dialog.js'
import './crux_account_email_input.js'
import './crux_account_password_input.js'
import { CruxAccountSignInDialogElement } from './crux_account_sign_in_dialog.js'
import type { EmailInputEventDetail } from './crux_account_email_input.js'
import type { PasswordInputEventDetail } from './crux_account_password_input.js'

export function getHtml(this: CruxAccountSignInDialogElement) {
  return html`<!--_html_template_start_-->
    <crux-account-dialog
      dialog-description="$i18n{CRUX_ACCOUNT_DESCRIPTION}"
      dialog-title="$i18n{CRUX_ACCOUNT_SIGN_IN_DIALOG_TITLE}"
      show-back-button
    >
      <div slot="inputs">
        <crux-account-email-input
          @email-input=${(e: CustomEvent<EmailInputEventDetail>) => {
            this.email = e.detail.email
            this.isEmailValid = e.detail.isValid
          }}
        >
        </crux-account-email-input>
        <crux-account-password-input
          .isCapsLockOn=${this.isCapsLockOn}
          label="$i18n{CRUX_ACCOUNT_PASSWORD_INPUT_LABEL}"
          placeholder="$i18n{CRUX_ACCOUNT_PASSWORD_INPUT_PLACEHOLDER}"
          @password-input=${(e: CustomEvent<PasswordInputEventDetail>) => {
            this.password = e.detail.password
            this.isPasswordValid = e.detail.isValid
          }}
        >
          <leo-link
            slot="label-extra"
            class="forgot-password"
            @click=${() => this.fire('forgot-password-button-clicked')}
          >
            $i18n{CRUX_ACCOUNT_FORGOT_PASSWORD_BUTTON_LABEL}
          </leo-link>
        </crux-account-password-input>
      </div>
      <leo-button
        slot="buttons"
        ?isDisabled="${!this.isEmailValid
        || !this.isPasswordValid
        || this.isSubmitting}"
        @click=${this.onSignInButtonClicked}
      >
        $i18n{CRUX_ACCOUNT_SIGN_IN_BUTTON_LABEL}
      </leo-button>
    </crux-account-dialog>
    <!--_html_template_end_-->`
}

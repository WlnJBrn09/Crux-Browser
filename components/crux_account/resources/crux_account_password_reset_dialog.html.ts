/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_dialog.js'
import './crux_account_email_input.js'
import { CruxAccountPasswordResetDialogElement } from './crux_account_password_reset_dialog.js'
import type { EmailInputEventDetail } from './crux_account_email_input.js'

export function getHtml(this: CruxAccountPasswordResetDialogElement) {
  return html`<!--_html_template_start_-->
    <crux-account-dialog
      dialog-description="$i18n{CRUX_ACCOUNT_FORGOT_PASSWORD_DIALOG_DESCRIPTION}"
      dialog-title="$i18n{CRUX_ACCOUNT_FORGOT_PASSWORD_DIALOG_TITLE}"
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
      </div>
      <leo-button
        slot="buttons"
        ?isDisabled="${!this.isEmailValid || this.isSubmitting}"
        @click=${this.onResetPasswordButtonClicked}
      >
        $i18n{CRUX_ACCOUNT_RESET_PASSWORD_BUTTON_LABEL}
      </leo-button>
    </crux-account-dialog>
    <!--_html_template_end_-->`
}

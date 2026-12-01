/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_dialog.js'
import './crux_account_otp_input.js'
import { CruxAccountOtpDialogElement } from './crux_account_otp_dialog.js'
import type { OtpInputEventDetail } from './crux_account_otp_input.js'

export function getHtml(this: CruxAccountOtpDialogElement) {
  return html`<!--_html_template_start_-->
    <crux-account-dialog
      dialog-description="$i18n{CRUX_ACCOUNT_OTP_DIALOG_DESCRIPTION}"
      dialog-title="$i18n{CRUX_ACCOUNT_OTP_DIALOG_TITLE}"
    >
      <div slot="inputs">
        <crux-account-otp-input
          length="6"
          @otp-input=${(e: CustomEvent<OtpInputEventDetail>) => {
            this.code = e.detail.code
            this.isCodeValid = e.detail.isCodeValid
          }}
        >
        </crux-account-otp-input>
      </div>
      <leo-button
        slot="buttons"
        ?isDisabled="${!this.isCodeValid || this.isConfirmingCode}"
        @click=${this.onConfirmCodeButtonClicked}
      >
        $i18n{CRUX_ACCOUNT_CONFIRM_CODE_BUTTON_LABEL}
      </leo-button>
      <leo-button
        slot="buttons"
        ?isDisabled="${this.isResendingConfirmationEmail}"
        kind="plain"
        @click=${this.onResendEmailCodeButtonClicked}
      >
        $i18n{CRUX_ACCOUNT_RESEND_EMAIL_CODE_BUTTON_LABEL}
      </leo-button>
    </crux-account-dialog>
    <!--_html_template_end_-->`
}

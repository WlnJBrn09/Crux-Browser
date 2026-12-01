/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html, nothing } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_email_input.js'
import './crux_account_password_input.js'
import { CruxAccountCredentialsDialogElement } from './crux_account_credentials_dialog.js'
import type { EmailInputEventDetail } from './crux_account_email_input.js'
import type { PasswordInputEventDetail } from './crux_account_password_input.js'
import type { PasswordStrengthChangedEventDetail } from './crux_account_password_strength_meter.js'

export function getHtml(this: CruxAccountCredentialsDialogElement) {
  return html`<!--_html_template_start_-->
    <crux-account-dialog
      .dialogDescription=${!this.verification
        ? '$i18n{CRUX_ACCOUNT_DESCRIPTION}'
        : '$i18n{CRUX_ACCOUNT_SET_NEW_PASSWORD_DIALOG_DESCRIPTION}'}
      .dialogTitle=${!this.verification
        ? '$i18n{CRUX_ACCOUNT_CREATE_DIALOG_TITLE}'
        : this.isChangePassword()
          ? '$i18n{CRUX_ACCOUNT_CHANGE_PASSWORD_DIALOG_TITLE}'
          : '$i18n{CRUX_ACCOUNT_SET_NEW_PASSWORD_DIALOG_TITLE}'}
      ?show-back-button="${!this.verification}"
    >
      <div slot="inputs">
        ${!this.verification
          ? html`<crux-account-email-input
              block-crux-alias
              @email-input=${(e: CustomEvent<EmailInputEventDetail>) => {
                this.email = e.detail.email
                this.isEmailValid = e.detail.isValid
              }}
            >
            </crux-account-email-input>`
          : nothing}
        <crux-account-password-input
          .config=${{
            mode: 'strength',
            onPasswordStrengthChanged: (
              detail: PasswordStrengthChangedEventDetail,
            ) => {
              this.isPasswordStrongEnough = detail.isStrongEnough
            },
          }}
          .isCapsLockOn=${this.isCapsLockOn}
          label="$i18n{CRUX_ACCOUNT_CREATE_PASSWORD_INPUT_LABEL}"
          placeholder="$i18n{CRUX_ACCOUNT_PASSWORD_INPUT_PLACEHOLDER}"
          @password-input=${(e: CustomEvent<PasswordInputEventDetail>) => {
            this.password = e.detail.password
            this.isPasswordValid = e.detail.isValid
          }}
        >
        </crux-account-password-input>
        <crux-account-password-input
          .config=${{ mode: 'confirmation', confirmPassword: this.password }}
          .isCapsLockOn=${this.isCapsLockOn}
          label="$i18n{CRUX_ACCOUNT_CONFIRM_PASSWORD_INPUT_LABEL}"
          placeholder="$i18n{CRUX_ACCOUNT_CONFIRM_PASSWORD_INPUT_PLACEHOLDER}"
          @password-input=${(e: CustomEvent<PasswordInputEventDetail>) => {
            this.passwordConfirmation = e.detail.password
          }}
        >
        </crux-account-password-input>
      </div>
      <leo-button
        slot="buttons"
        ?isDisabled="${(!this.verification && !this.isEmailValid)
        || !this.isPasswordValid
        || !this.isPasswordStrongEnough
        || this.passwordConfirmation !== this.password
        || this.isSubmitting}"
        @click=${this.onSubmitButtonClicked}
      >
        ${!this.verification
          ? '$i18n{CRUX_ACCOUNT_CREATE_ACCOUNT_BUTTON_LABEL}'
          : this.isChangePassword()
            ? '$i18n{CRUX_ACCOUNT_CHANGE_PASSWORD_BUTTON_LABEL}'
            : '$i18n{CRUX_ACCOUNT_SET_NEW_PASSWORD_BUTTON_LABEL}'}
      </leo-button>
    </crux-account-dialog>
    <!--_html_template_end_-->`
}

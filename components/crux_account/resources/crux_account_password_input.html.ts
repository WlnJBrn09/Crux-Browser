/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_password_icons.js'
import './crux_account_password_strength_meter.js'
import { freezeWhen } from './crux_account_common.js'
import {
  CruxAccountPasswordInputElement,
  MAX_PASSWORD_LENGTH,
} from './crux_account_password_input.js'

export function getHtml(this: CruxAccountPasswordInputElement) {
  return html`<!--_html_template_start_-->
    <leo-input
      maxlength=${MAX_PASSWORD_LENGTH}
      placeholder=${this.placeholder}
      showErrors
      type="password"
      @blur=${this.focusHandler}
      @focus=${this.focusHandler}
      @input=${this.onInput}
      @toggle-visibility=${this.onToggleVisibility}
    >
      <div class="label-container">
        <div class="label ${this.shouldStyleAsError() ? 'error' : ''}">
          ${this.label}
        </div>
        <slot name="label-extra"></slot>
      </div>
      <crux-account-password-icons
        slot="right-icon"
        .isCapsLockOn=${this.isCapsLockOn}
        .isInputFocused=${this.isInputFocused}
      >
      </crux-account-password-icons>
      <div
        class="dropdown ${this.shouldShowDropdown() ? 'visible' : ''}"
        slot="errors"
      >
        <!-- Note: .dropdown-content is included in each branch (rather than
             wrapping the entire ternary) to ensure the fadeIn animation triggers
             on content changes. When Lit replaces one branch with another, it
             removes the old .dropdown-content and inserts a new one, causing the
             animation to run.

             freezeWhen directive freezes the previous content when password
             is empty (dropdown collapsing), preventing flashes during animation. -->
        ${freezeWhen(
          this.password.length === 0,
          this.config.mode === 'confirmation'
            ? html`${this.password === this.confirmPassword()
                ? html`
                    <div class="dropdown-content">
                      <leo-icon name="check-circle-filled"></leo-icon>
                      <div>
                        $i18n{CRUX_ACCOUNT_CONFIRM_PASSWORD_INPUT_SUCCESS_MESSAGE}
                      </div>
                    </div>
                  `
                : html`
                    <div class="dropdown-content">
                      <leo-icon name="warning-triangle-filled"></leo-icon>
                      <div>
                        $i18n{CRUX_ACCOUNT_CONFIRM_PASSWORD_INPUT_ERROR_MESSAGE}
                      </div>
                    </div>
                  `}`
            : html`${this.config.mode === 'strength' && this.isValid()
                ? html`<div class="dropdown-content">
                    <crux-account-password-strength-meter
                      password=${this.password}
                      @password-strength-changed=${this
                        .onPasswordStrengthChanged}
                    >
                    </crux-account-password-strength-meter>
                  </div>`
                : html`
                    <div class="dropdown-content">
                      <leo-icon name="warning-triangle-filled"></leo-icon>
                      <div>
                        $i18n{CRUX_ACCOUNT_PASSWORD_INPUT_WHITESPACE_ERROR_MESSAGE}
                      </div>
                    </div>
                  `}`,
        )}
      </div>
    </leo-input>
    <!--_html_template_end_-->`
}

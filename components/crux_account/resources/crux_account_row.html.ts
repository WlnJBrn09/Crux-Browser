/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html, nothing } from '//resources/lit/v3_0/lit.rollup.js'

import './crux_account_details.js'
import './crux_account_logged_out_row.js'
import {
  AccountStateFieldTags,
  whichAccountState,
} from './crux_account.mojom-webui.js'
import { CruxAccountRowElement } from './crux_account_row.js'

export function getHtml(this: CruxAccountRowElement) {
  return html`${this.state !== undefined
    ? html`${whichAccountState(this.state) === AccountStateFieldTags.LOGGED_IN
        ? html` <crux-account-details
            .browserProxy=${this.browserProxy}
            .state=${this.state.loggedIn}
          >
          </crux-account-details>`
        : html` <crux-account-logged-out-row
            .browserProxy=${this.browserProxy}
            .state=${this.state.loggedOut}
          >
          </crux-account-logged-out-row>`}`
    : nothing}`
}

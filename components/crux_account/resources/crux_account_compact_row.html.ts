/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import { html, nothing } from '//resources/lit/v3_0/lit.rollup.js'
import { loadTimeData } from '//resources/js/load_time_data.js'

import './crux_account_link_row.js'
import { CruxAccountCompactRowElement } from './crux_account_compact_row.js'
import { CruxAccountSettingsStrings } from './crux_components_webui_strings.js'

export function getHtml(this: CruxAccountCompactRowElement) {
  return html`${this.description
    ? html`<crux-account-link-row
        class=${this.actionRequired ? 'action-required' : ''}
        icon="social-crux-release-favicon-fullheight-color"
        .label=${loadTimeData.getString(
          CruxAccountSettingsStrings.CRUX_ACCOUNT_TITLE,
        )}
        .description=${this.description}
        .page=${this.page}
      >
      </crux-account-link-row>`
    : nothing}`
}

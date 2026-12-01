// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import {html} from '//resources/lit/v3_0/lit.rollup.js'
import {loadTimeData} from '//resources/js/load_time_data.js'

import {CruxAccountSettingsStrings} from '../crux_components_webui_strings.js'
import {SettingsCruxAccountPageElement} from './crux_account_page.js'

export function getHtml(this: SettingsCruxAccountPageElement) {
  return html`<settings-subpage
    page-title=${loadTimeData.getString(
      CruxAccountSettingsStrings.CRUX_ACCOUNT_TITLE,
    )}
    class="multi-card"
  >
    <settings-section>
      <crux-account-row></crux-account-row>
    </settings-section>
  </settings-subpage>`
}

// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js'

import '../settings_page/settings_section.js'
import '../default_browser_page/default_browser_page.js'
import '../on_startup_page/on_startup_page.js'
import {getTemplate} from './getting_started.html.js'

import {SettingsViewMixin} from '../settings_page/settings_view_mixin.js'

// <if expr="enable_pin_shortcut">
import '../pin_shortcut_page/pin_shortcut_page.js'
// </if>

// The Start page: default browser, what opens at startup, and (in the index)
// the new tab page.
export class CruxSettingsGettingStarted extends SettingsViewMixin(PolymerElement) {
  static get is() {
    return 'crux-settings-getting-started'
  }

  static get template() {
    return getTemplate()
  }
}

customElements.define(CruxSettingsGettingStarted.is, CruxSettingsGettingStarted);

// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import 'chrome://resources/cr_elements/cr_link_row/cr_link_row.js'
import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js'

import '../people_page/people_page.js'
import '../settings_page/settings_section.js'
import '../settings_shared.css.js'
import {SettingsViewMixin} from '../settings_page/settings_view_mixin.js'

import {CruxProfilesBrowserProxyImpl} from './crux_profiles_browser_proxy.js'
import {getTemplate} from './crux_profiles_page.html.js'

// Profiles are kept only on this device. This page edits the current one,
// imports data into it, and opens the profile picker to add or switch.
export class SettingsCruxProfilesPageElement extends
    SettingsViewMixin(PolymerElement) {
  static get is() {
    return 'settings-crux-profiles-page'
  }

  static get template() {
    return getTemplate()
  }

  private browserProxy_ = CruxProfilesBrowserProxyImpl.getInstance()

  private onAddProfileClick_() {
    this.browserProxy_.addProfile()
  }

  private onManageProfilesClick_() {
    this.browserProxy_.openProfilePicker()
  }

  override getAssociatedControlFor(childViewId: string): HTMLElement {
    switch (childViewId) {
      case 'manageProfile':
        return this.shadowRoot!.querySelector('settings-people-page')!
            .shadowRoot.querySelector<HTMLElement>('#edit-profile')!
      default:
        throw new Error(`Unknown child view id: ${childViewId}`)
    }
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'settings-crux-profiles-page': SettingsCruxProfilesPageElement
  }
}

customElements.define(
    SettingsCruxProfilesPageElement.is, SettingsCruxProfilesPageElement)

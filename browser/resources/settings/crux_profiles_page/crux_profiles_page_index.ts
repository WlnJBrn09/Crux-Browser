// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import 'chrome://resources/cr_elements/cr_view_manager/cr_view_manager.js'
import './crux_profiles_page.js'
import '../people_page/manage_profile.js'
import '../settings_shared.css.js'

import type {CrViewManagerElement} from 'chrome://resources/cr_elements/cr_view_manager/cr_view_manager.js'
import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js'

import {routes} from '../route.js'
import {RouteObserverMixin} from '../router.js'
import type {Route} from '../router.js'
import type {SettingsPlugin} from '../settings_main/settings_plugin.js'
import {SearchableViewContainerMixin} from '../settings_page/searchable_view_container_mixin.js'

import {getTemplate} from './crux_profiles_page_index.html.js'

export interface SettingsCruxProfilesPageIndexElement {
  $: {
    viewManager: CrViewManagerElement,
  }
}

const SettingsCruxProfilesPageIndexElementBase =
    SearchableViewContainerMixin(RouteObserverMixin(PolymerElement))

export class SettingsCruxProfilesPageIndexElement extends
    SettingsCruxProfilesPageIndexElementBase implements SettingsPlugin {
  static get is() {
    return 'settings-crux-profiles-page-index'
  }

  static get template() {
    return getTemplate()
  }

  override currentRouteChanged(newRoute: Route, oldRoute?: Route) {
    super.currentRouteChanged(newRoute, oldRoute)

    // Wait for the child views' own route observers to run first.
    queueMicrotask(() => {
      switch (newRoute) {
        case routes.PROFILES:
        case routes.IMPORT_DATA:
        case routes.BASIC:
          this.$.viewManager.switchView('parent', 'no-animation',
                                        'no-animation')
          break
        case routes.MANAGE_PROFILE:
          this.$.viewManager.switchView('manageProfile', 'no-animation',
                                        'no-animation')
          break
        default:
          break
      }
    })
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'settings-crux-profiles-page-index': SettingsCruxProfilesPageIndexElement
  }
}

customElements.define(SettingsCruxProfilesPageIndexElement.is,
                      SettingsCruxProfilesPageIndexElement)

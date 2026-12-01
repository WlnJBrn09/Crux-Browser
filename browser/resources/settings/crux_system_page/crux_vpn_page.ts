// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import 'chrome://resources/cr_elements/cr_button/cr_button.js';
import 'chrome://resources/cr_elements/cr_icon_button/cr_icon_button.js';

import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js'
import {BaseMixin} from '../base_mixin.js'
import {getTemplate} from './crux_vpn_page.html.js'
import {WebUiListenerMixin, WebUiListenerMixinInterface} from '/shared/settings/web_ui_listener_mixin.js';
import {CruxVPNBrowserProxy, CruxVPNBrowserProxyImpl} from './crux_vpn_browser_proxy.js';
import {I18nMixin, I18nMixinInterface} from 'chrome://resources/cr_elements/i18n_mixin.js'
import {SettingsToggleButtonElement} from '../controls/settings_toggle_button.js'

export interface SettingsCruxVpnPageElement {
  $: {
    // <if expr="is_win">
    toggleShowInSystemTray: SettingsToggleButtonElement
    // </if>
  }
}

const SettingsCruxVpnPageElementBase =
  BaseMixin(I18nMixin(WebUiListenerMixin(
    PolymerElement))) as {
    new(): PolymerElement &
           WebUiListenerMixinInterface &
           I18nMixinInterface
  }

/**
 * 'settings-crux-vpn-page' is the settings page containing
 * crux's vpn features.
 */
export class SettingsCruxVpnPageElement
    extends SettingsCruxVpnPageElementBase {

  static get is() {
    return 'settings-crux-vpn-page'
  }

  static get template() {
    return getTemplate()
  }

  static get properties() {
    return {
      // <if expr="is_win">
      showInSystemTray_: Boolean
      // </if>
    }
  }

  private toggleWireguardSubLabel_: String;
  private cruxVpnConnected_: Boolean = false;
  // <if expr="is_win">
  declare showInSystemTray_: boolean;
  // </if>
  private vpnBrowserProxy_: CruxVPNBrowserProxy =
    CruxVPNBrowserProxyImpl.getInstance();

  override ready() {
    super.ready();
    this.addWebUiListener('crux-vpn-state-change',
      this.onVpnStateChange.bind(this))
    // <if expr="is_win">
    this.vpnBrowserProxy_.isCruxVpnConnected()
      .then(this.onVpnStateChange.bind(this))
    this.vpnBrowserProxy_.showInSystemTray().then((enabled: boolean) => {
      this.showInSystemTray_ = enabled
    })
    // </if>
  }

  private onVpnStateChange(connected: boolean) {
    this.cruxVpnConnected_ = connected
    this.updateState()
  }

  // <if expr="is_win">
  onToggleShowInSystemTrayChange_ () {
    this.vpnBrowserProxy_.
      setShowInSystemTray(this.$.toggleShowInSystemTray.checked)
  }
  // </if>

  private updateState() {
    this.toggleWireguardSubLabel_ = this.cruxVpnConnected_ ?
      this.i18n('sublabelVpnConnected') : ''
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'settings-crux-vpn-page': SettingsCruxVpnPageElement
  }
}

customElements.define(
  SettingsCruxVpnPageElement.is, SettingsCruxVpnPageElement)

// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import 'chrome://resources/cr_elements/cr_button/cr_button.js';
import '../settings_shared.css.js';

import {I18nMixin, I18nMixinInterface} from 'chrome://resources/cr_elements/i18n_mixin.js';
import {loadTimeData} from 'chrome://resources/js/load_time_data.js';
import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js';

import {BaseMixin} from '../base_mixin.js';
import {getTemplate} from './crux_origin_onboarding.html.js';
import * as CruxOriginMojom from '../crux_origin_settings.mojom-webui.js';

const SettingsCruxOriginOnboardingElementBase =
    BaseMixin(I18nMixin(PolymerElement)) as {
      new (): PolymerElement & I18nMixinInterface
    };

/**
 * 'settings-crux-origin-onboarding' is the settings section for
 * introducing Crux Origin to users who don't have it enabled yet.
 */
export class SettingsCruxOriginOnboardingElement extends
    SettingsCruxOriginOnboardingElementBase {
  static get is() {
    return 'settings-crux-origin-onboarding';
  }

  static get template() {
    return getTemplate();
  }

  private onBuyNowClick_() {
    window.open(
        loadTimeData.getString('cruxOriginBuyUrl'),
        '_blank',
        'noopener');
  }

  private onRestorePurchaseClick_() {
    window.open(
        loadTimeData.getString('cruxOriginRestoreUrl'),
        '_blank',
        'noopener');
  }

  private onLearnMoreClick_() {
    window.open(
        'https://support.brave.app/hc/en-us/articles/38561489788173',
        '_blank',
        'noopener');
  }

  private async onProceedFreeClick_() {
    const handler =
        CruxOriginMojom.CruxOriginSettingsHandler.getRemote();
    await handler.proceedFree();
    window.location.assign('chrome://settings/origin');
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'settings-crux-origin-onboarding': SettingsCruxOriginOnboardingElement;
  }
}

customElements.define(
    SettingsCruxOriginOnboardingElement.is,
    SettingsCruxOriginOnboardingElement);

// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import '../controls/settings_slider.js';
import '../controls/settings_toggle_button.js';
import '../settings_page/settings_section.js';

import {PrefServiceObserverMixinLit} from '/shared/settings/prefs2/pref_service_observer_mixin_lit.js';
import type {SliderTick} from 'chrome://resources/cr_elements/cr_slider/cr_slider.js';
import {CrLitElement} from 'chrome://resources/lit/v3_0/lit.rollup.js';
import type {PropertyValues} from 'chrome://resources/lit/v3_0/lit.rollup.js';

import {getSearchManager} from '../search_settings.js';
import type {SearchResult} from '../search_settings.js';
import type {SettingsPlugin} from '../settings_main/settings_plugin.js';

import {getCss} from './crux_mouse_page.css.js';
import {getHtml} from './crux_mouse_page.html.js';

type PrefObject<T> = chrome.settingsPrivate.PrefObject<T>;

function ticks(values: number[], unit = ''): SliderTick[] {
  return values.map(value => ({label: `${value}${unit}`, value,
                               ariaValue: undefined}));
}

// Every default (see crux_mouse_math.h) must be one of these ticks, or the
// slider snaps the pref to the nearest one.
const BASE_SPEEDS = [50, 100, 150, 200, 300, 400, 500, 700, 900, 1200];
const MAX_SPEEDS = [400, 800, 1200, 1600, 2000, 2500, 3000, 4000, 5000, 6000];
const ARROW_BASE_SPEEDS = [0.5, 0.75, 1, 1.25, 1.5, 2, 2.5, 3];
const ARROW_MAX_SPEEDS = [1.5, 2, 3, 4, 4.5, 5, 6, 8, 10];

const SettingsCruxMousePageElementBase =
    PrefServiceObserverMixinLit(CrLitElement);

/**
 * 'settings-crux-mouse-page' configures Crux Mouse (keyboard-driven cursor)
 * and accelerated arrow-key scrolling.
 */
export class SettingsCruxMousePageElement
    extends SettingsCruxMousePageElementBase implements SettingsPlugin {
  static get is() {
    return 'settings-crux-mouse-page';
  }

  static override get styles() {
    return getCss();
  }

  override render() {
    return getHtml.bind(this)();
  }

  static override get properties() {
    return {
      mouseEnabledPref_: {type: Object},
      accelerationPref_: {type: Object},
      arrowAccelerationPref_: {type: Object},
      baseSpeedPref_: {type: Object},
      maxSpeedPref_: {type: Object},
      arrowBaseSpeedPref_: {type: Object},
      arrowMaxSpeedPref_: {type: Object},
    };
  }

  protected accessor mouseEnabledPref_: PrefObject<boolean>|undefined;
  protected accessor accelerationPref_: PrefObject<boolean>|undefined;
  protected accessor arrowAccelerationPref_: PrefObject<boolean>|undefined;
  protected accessor baseSpeedPref_: PrefObject<number>|undefined;
  protected accessor maxSpeedPref_: PrefObject<number>|undefined;
  protected accessor arrowBaseSpeedPref_: PrefObject<number>|undefined;
  protected accessor arrowMaxSpeedPref_: PrefObject<number>|undefined;

  protected readonly baseSpeedTicks_ = ticks(BASE_SPEEDS);
  protected readonly maxSpeedTicks_ = ticks(MAX_SPEEDS);
  protected readonly arrowBaseTicks_ = ticks(ARROW_BASE_SPEEDS, '×');
  protected readonly arrowMaxTicks_ = ticks(ARROW_MAX_SPEEDS, '×');

  override connectedCallback() {
    super.connectedCallback();
    this.mirrorPrefs({
      'crux.mouse.enabled': 'mouseEnabledPref_',
      'crux.mouse.acceleration_enabled': 'accelerationPref_',
      'crux.scroll.arrow_acceleration_enabled': 'arrowAccelerationPref_',
      'crux.mouse.base_speed': 'baseSpeedPref_',
      'crux.mouse.max_speed': 'maxSpeedPref_',
      'crux.scroll.arrow_base_speed': 'arrowBaseSpeedPref_',
      'crux.scroll.arrow_max_speed': 'arrowMaxSpeedPref_',
    });
  }

  override updated(changedProperties: PropertyValues<this>) {
    super.updated(changedProperties);
    const changed = changedProperties as Map<PropertyKey, unknown>;
    this.enforceSpeedOrder_(
        changed.has('baseSpeedPref_'),
        changed.has('maxSpeedPref_'),
        this.baseSpeedPref_,
        this.maxSpeedPref_,
        'crux.mouse.base_speed',
        'crux.mouse.max_speed',
        BASE_SPEEDS,
        MAX_SPEEDS);
    this.enforceSpeedOrder_(
        changed.has('arrowBaseSpeedPref_'),
        changed.has('arrowMaxSpeedPref_'),
        this.arrowBaseSpeedPref_,
        this.arrowMaxSpeedPref_,
        'crux.scroll.arrow_base_speed',
        'crux.scroll.arrow_max_speed',
        ARROW_BASE_SPEEDS,
        ARROW_MAX_SPEEDS);
  }

  // Keep persisted max_speed >= base_speed so the sliders match Sanitized().
  private enforceSpeedOrder_(
      baseChanged: boolean,
      maxChanged: boolean,
      basePref: PrefObject<number>|undefined,
      maxPref: PrefObject<number>|undefined,
      baseKey: string,
      maxKey: string,
      baseTicks: number[],
      maxTicks: number[]) {
    if ((!baseChanged && !maxChanged) || !basePref || !maxPref) {
      return;
    }
    if (maxPref.value >= basePref.value) {
      return;
    }
    if (maxChanged && !baseChanged) {
      const loweredBase =
          [...baseTicks].reverse().find(v => v <= maxPref.value) ??
          baseTicks[0];
      if (loweredBase !== basePref.value) {
        chrome.settingsPrivate.setPref(baseKey, loweredBase);
      }
    } else {
      const raisedMax = maxTicks.find(v => v >= basePref.value) ??
          maxTicks[maxTicks.length - 1];
      if (raisedMax !== maxPref.value) {
        chrome.settingsPrivate.setPref(maxKey, raisedMax);
      }
    }
  }

  protected isMouseDisabled_(): boolean {
    return !this.mouseEnabledPref_?.value;
  }

  protected isMaxSpeedDisabled_(): boolean {
    return this.isMouseDisabled_() || !this.accelerationPref_?.value;
  }

  protected isArrowMaxDisabled_(): boolean {
    return !this.arrowAccelerationPref_?.value;
  }

  async searchContents(query: string): Promise<SearchResult> {
    const searchRequest = await getSearchManager().search(query, this);
    return searchRequest.getSearchResult();
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'settings-crux-mouse-page': SettingsCruxMousePageElement;
  }
}

customElements.define(
    SettingsCruxMousePageElement.is, SettingsCruxMousePageElement);

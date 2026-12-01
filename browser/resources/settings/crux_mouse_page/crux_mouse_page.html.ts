// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import {html} from 'chrome://resources/lit/v3_0/lit.rollup.js';

import type {SettingsCruxMousePageElement} from './crux_mouse_page.js';

export function getHtml(this: SettingsCruxMousePageElement) {
  // clang-format off
  return html`<!--_html_template_start_-->
<settings-section id="cruxMouse" page-title="$i18n{cruxMouseTitle}">
  <settings-toggle-button id="enabledToggle" class="first"
      pref-key="crux.mouse.enabled"
      label="$i18n{cruxMouseEnabledLabel}"
      sub-label="$i18n{cruxMouseEnabledSubLabel}">
  </settings-toggle-button>
  <div class="cr-row">
    <div class="flex cr-padded-text" aria-hidden="true">
      $i18n{cruxMouseSpeedLabel}
    </div>
    <settings-slider id="baseSpeedSlider"
        pref-key="crux.mouse.base_speed"
        .ticks="${this.baseSpeedTicks_}"
        ?disabled="${this.isMouseDisabled_()}"
        label-aria="$i18n{cruxMouseSpeedLabel}"
        label-min="$i18n{cruxMouseSlow}" label-max="$i18n{cruxMouseFast}">
    </settings-slider>
  </div>
  <settings-toggle-button id="accelerationToggle" class="hr"
      pref-key="crux.mouse.acceleration_enabled"
      ?disabled="${this.isMouseDisabled_()}"
      label="$i18n{cruxMouseAccelerationLabel}"
      sub-label="$i18n{cruxMouseAccelerationSubLabel}">
  </settings-toggle-button>
  <div class="cr-row">
    <div class="flex cr-padded-text" aria-hidden="true">
      $i18n{cruxMouseMaxSpeedLabel}
    </div>
    <settings-slider id="maxSpeedSlider"
        pref-key="crux.mouse.max_speed"
        .ticks="${this.maxSpeedTicks_}"
        ?disabled="${this.isMaxSpeedDisabled_()}"
        label-aria="$i18n{cruxMouseMaxSpeedLabel}"
        label-min="$i18n{cruxMouseSlow}" label-max="$i18n{cruxMouseFast}">
    </settings-slider>
  </div>
  <div class="cr-row">
    <div class="flex">
      <div class="cr-padded-text">$i18n{cruxMouseKeysLabel}</div>
      <table id="keybindings" class="secondary">
        <tr>
          <td><kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>←↑→↓</kbd></td>
          <td>$i18n{cruxMouseKeyMove}</td>
        </tr>
        <tr>
          <td><kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Space</kbd></td>
          <td>$i18n{cruxMouseKeyLeftClick}</td>
        </tr>
        <tr>
          <td><kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Shift</kbd>+<kbd>Space</kbd></td>
          <td>$i18n{cruxMouseKeyRightClick}</td>
        </tr>
        <tr>
          <td><kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Space</kbd>+<kbd>←↑→↓</kbd></td>
          <td>$i18n{cruxMouseKeyDrag}</td>
        </tr>
      </table>
    </div>
  </div>
</settings-section>

<settings-section id="cruxArrowScroll"
    page-title="$i18n{cruxArrowScrollTitle}">
  <settings-toggle-button id="arrowAccelerationToggle" class="first"
      pref-key="crux.scroll.arrow_acceleration_enabled"
      label="$i18n{cruxArrowScrollLabel}"
      sub-label="$i18n{cruxArrowScrollSubLabel}">
  </settings-toggle-button>
  <div class="cr-row">
    <div class="flex cr-padded-text" aria-hidden="true">
      $i18n{cruxArrowScrollBaseLabel}
    </div>
    <settings-slider id="arrowBaseSlider"
        pref-key="crux.scroll.arrow_base_speed"
        .ticks="${this.arrowBaseTicks_}"
        label-aria="$i18n{cruxArrowScrollBaseLabel}"
        label-min="$i18n{cruxMouseSlow}" label-max="$i18n{cruxMouseFast}">
    </settings-slider>
  </div>
  <div class="cr-row">
    <div class="flex cr-padded-text" aria-hidden="true">
      $i18n{cruxArrowScrollMaxLabel}
    </div>
    <settings-slider id="arrowMaxSlider"
        pref-key="crux.scroll.arrow_max_speed"
        .ticks="${this.arrowMaxTicks_}"
        ?disabled="${this.isArrowMaxDisabled_()}"
        label-aria="$i18n{cruxArrowScrollMaxLabel}"
        label-min="$i18n{cruxMouseSlow}" label-max="$i18n{cruxMouseFast}">
    </settings-slider>
  </div>
</settings-section>
<!--_html_template_end_-->`;
  // clang-format on
}

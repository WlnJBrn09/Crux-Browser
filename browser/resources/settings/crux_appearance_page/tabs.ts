// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import '../settings_shared.css.js'
import '../settings_vars.css.js'

import {PrefServiceObserverMixin, PrefServiceObserverMixinInterface} from '/shared/settings/prefs2/pref_service_observer_mixin.js';
import {I18nMixin, I18nMixinInterface} from 'chrome://resources/cr_elements/i18n_mixin.js'
import {WebUiListenerMixin, WebUiListenerMixinInterface} from '/shared/settings/web_ui_listener_mixin.js'
import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js'
import {OpenWindowProxyImpl} from 'chrome://resources/js/open_window_proxy.js';
import {sendWithPromise} from 'chrome://resources/js/cr.js'
import {assert} from 'chrome://resources/js/assert.js'

import {SettingsToggleButtonElement} from '../controls/settings_toggle_button.js'
import {loadTimeData} from '../i18n_setup.js'

import {getTemplate} from './tabs.html.js'

const SettingsCruxAppearanceTabsElementBase =
    WebUiListenerMixin(PrefServiceObserverMixin(I18nMixin(PolymerElement))) as {
  new (): PolymerElement & I18nMixinInterface &
      WebUiListenerMixinInterface & PrefServiceObserverMixinInterface
}

type PrefObject<T> = chrome.settingsPrivate.PrefObject<T>

export class SettingsCruxAppearanceTabsElement extends SettingsCruxAppearanceTabsElementBase {
  static get is() {
    return 'settings-crux-appearance-tabs'
  }

  static get template() {
    return getTemplate()
  }

  static get properties() {
    return {
      // Same order as the Ctrl+L menu.
      cruxTabModes_: {
        readOnly: true,
        type: Array,
        value() {
          return [
            {
              value: 3,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeClassic',
              ),
            },
            {
              value: 1,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeHorizontal',
              ),
            },
            {
              value: 4,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeClassicVertical',
              ),
            },
            {
              value: 0,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeVertical',
              ),
            },
            {
              value: 2,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeSafari',
              ),
            },
            {
              value: 5,
              name: loadTimeData.getString(
                'appearanceSettingsCruxTabModeCruxSafari',
              ),
            },
          ]
        },
      },
      tabMinWidthModes_: {
        readOnly: true,
        type: Array,
        value() {
          return [
            {
              value: 0,
              hidden: true,
            },
            {
              value: 1,
              name: loadTimeData.getString('appearanceSettingsTabMinWidthMinimum'),
            },
            {
              value: 2,
              name: loadTimeData.getString('appearanceSettingsTabMinWidthMedium'),
            },
            {
              value: 3,
              name: loadTimeData.getString('appearanceSettingsTabMinWidthLarge'),
            },
            {
              value: 4,
              name: loadTimeData.getString('appearanceSettingsTabMinWidthFull'),
            },
          ]
        },
      },
      tabTooltipModes_: {
        readyOnly: true,
        type: Array,
        value() {
          return [
            {
              value: 1,
              name: loadTimeData.getString('appearanceSettingsTabHoverModeCard')
            },
            {
              value: 2,
              name: loadTimeData.getString(
                'appearanceSettingsTabHoverModeCardWithPreview')
            },
            {
              value: 0,
              name: loadTimeData.getString('appearanceSettingsTabHoverModeTooltip')
            }
          ]
        }
      },
      verticalTabsToggleEnabled_: {
        type: Boolean,
        value: true,
      },

      // Mirrored from the global PrefService, purely to evaluate dom-if
      // conditions and computed bindings in this element's own template. The
      // controls themselves read/write via `pref-key` directly.
      verticalTabsEnabledPref_: Object,
      verticalTabsCollapsedPref_: Object,
      verticalTabsHideCompletelyWhenCollapsedPref_: Object,
      verticalTabsFloatingPref_: Object,
      verticalTabsShowToggleButtonPref_: Object,
      scrollableHorizontalTabStripPref_: Object,
      focusModeEnabledPref_: Object,
      compactHorizontalTabsPref_: Object,
      cruxTabModePref_: Object,

      // Resolved once at page load: which pref backs the "float on mouse
      // over" control depends on whether upstream's vertical tabs feature
      // (rather than Crux's own implementation) is the one actually live.
      // See VerticalTabController::SupportsCruxVerticalTabs().
      floatingModePrefKey_: {
        type: String,
        readOnly: true,
        value() {
          return loadTimeData.getBoolean('isUpstreamVerticalTabsFeatureEnabled')
              ? 'vertical_tabs.expand_on_hover'
              : 'crux.tabs.vertical_tabs_floating_enabled'
        },
      },

      // Resolved once at page load: which pref backs the "Use vertical tabs"
      // toggle depends on whether upstream's vertical tabs feature (rather than
      // Crux's own implementation) is the one actually live.
      verticalTabsEnabledPrefKey_: {
        type: String,
        readOnly: true,
        value() {
          return loadTimeData.getBoolean('isUpstreamVerticalTabsFeatureEnabled')
              ? 'vertical_tabs.enabled'
              : 'crux.tabs.vertical_tabs_enabled'
        },
      },
    }
  }

  static get observers() {
    return [
      'syncCruxTabMode_(verticalTabsEnabledPref_.value, ' +
          'verticalTabsCollapsedPref_.value, ' +
          'verticalTabsHideCompletelyWhenCollapsedPref_.value, ' +
          'verticalTabsFloatingPref_.value, ' +
          'focusModeEnabledPref_.value, ' +
          'compactHorizontalTabsPref_.value)',
    ]
  }

  declare private cruxTabModes_: Array<{value: number, name: string}>
  declare private tabMinWidthModes_: Array<{
    value: number,
    name: string,
    hidden?: boolean,
  }>
  declare private tabTooltipModes_:
      Array<{value: number, name: string}>
  declare private verticalTabsToggleEnabled_: boolean
  declare private verticalTabsEnabledPref_: PrefObject<boolean>|undefined
  declare private verticalTabsCollapsedPref_: PrefObject<boolean>|undefined
  declare private verticalTabsHideCompletelyWhenCollapsedPref_:
      PrefObject<boolean>|undefined
  declare private verticalTabsFloatingPref_: PrefObject<boolean>|undefined
  declare private verticalTabsShowToggleButtonPref_: PrefObject<boolean>|undefined
  declare private scrollableHorizontalTabStripPref_: PrefObject<boolean>|undefined
  declare private focusModeEnabledPref_: PrefObject<boolean>|undefined
  declare private compactHorizontalTabsPref_: PrefObject<boolean>|undefined
  declare private cruxTabModePref_: PrefObject<number>|undefined
  declare private floatingModePrefKey_: string
  declare private verticalTabsEnabledPrefKey_: string
  private syncTabModeTimer_ = 0

  override connectedCallback() {
    super.connectedCallback()
    sendWithPromise<boolean>('getIsVerticalTabsToggleEnabled').then(
        (enabled: boolean) => { this.verticalTabsToggleEnabled_ = enabled })
    this.addWebUiListener(
        'vertical-tabs-toggle-enabled-changed',
        (enabled: boolean) => { this.verticalTabsToggleEnabled_ = enabled })

    this.mirrorPrefs({
      // Mirror based on which backend is active
      [this.verticalTabsEnabledPrefKey_]: 'verticalTabsEnabledPref_',
      'crux.tabs.vertical_tabs_collapsed': 'verticalTabsCollapsedPref_',
      'crux.tabs.vertical_tabs_hide_completely_when_collapsed':
          'verticalTabsHideCompletelyWhenCollapsedPref_',
      [this.floatingModePrefKey_]: 'verticalTabsFloatingPref_',
      'crux.tabs.vertical_tabs_show_toggle_button':
          'verticalTabsShowToggleButtonPref_',
      'crux.tabs.scrollable_horizontal_tab_strip':
          'scrollableHorizontalTabStripPref_',
      'crux.focus_mode.enabled': 'focusModeEnabledPref_',
      'crux.tabs.compact_horizontal_tabs': 'compactHorizontalTabsPref_',
      'crux.tabs.crux_tab_mode': 'cruxTabModePref_',
    })
  }

  // Other UI (the tab context menu, focus mode) can change these prefs. Once
  // a burst of changes settles, fall back to the plain mode they amount to if
  // the stored layout no longer matches them; see GetEffectiveCruxTabMode().
  private syncCruxTabMode_() {
    clearTimeout(this.syncTabModeTimer_)
    this.syncTabModeTimer_ = setTimeout(() => this.doSyncCruxTabMode_(), 200)
  }

  private doSyncCruxTabMode_() {
    if (!this.verticalTabsEnabledPref_ || !this.focusModeEnabledPref_ ||
        !this.cruxTabModePref_) {
      return
    }
    const vertical = this.verticalTabsEnabledPref_.value
    const focus = this.focusModeEnabledPref_.value
    const autoHide =
        Boolean(this.verticalTabsHideCompletelyWhenCollapsedPref_?.value) ||
        (Boolean(this.verticalTabsCollapsedPref_?.value) &&
         Boolean(this.verticalTabsFloatingPref_?.value))
    const stored = this.cruxTabModePref_.value
    const matches: {[mode: number]: boolean} = {
      0: vertical && autoHide,
      4: vertical && !autoHide,
      1: !vertical && focus,
      5: !vertical && focus,
      2: !vertical && !focus,
      3: !vertical && !focus,
    }
    if (matches[stored]) {
      return
    }
    const derived = vertical ? (autoHide ? 0 : 4) : (focus ? 1 : 3)
    chrome.settingsPrivate.setPref('crux.tabs.crux_tab_mode', derived)
  }

  private onCruxTabModeChange_(e: Event) {
    const target = e.target as { pref?: PrefObject<number> } | null
    chrome.send('setCruxTabMode', [target?.pref?.value ?? 0])
  }

  private onOpenExtensionsClick_() {
    OpenWindowProxyImpl.getInstance().openUrl('chrome://extensions')
  }

  // On macOS the tab strip can't be switched while the window is fullscreen,
  // so run the toggle command instead of setting the pref. Like the tab
  // context menu, it shows a toast and switches once fullscreen is exited.
  private onVerticalTabsToggleChange_(e: Event) {
    const toggle = e.target
    assert(toggle instanceof SettingsToggleButtonElement)
    if (this.verticalTabsToggleEnabled_) {
      toggle.sendPrefChange()
      return
    }
    chrome.send('toggleVerticalTabs')
    toggle.resetToPrefValue()
  }

  private isSharedPinnedTabsEnabled_() {
    return loadTimeData.getBoolean('isSharedPinnedTabsEnabled')
  }

  private onDiscardRingTreatmentLearnMoreLinkClick_() {
    OpenWindowProxyImpl.getInstance().openUrl(
      loadTimeData.getString('discardRingTreatmentLearnMoreUrl'));
  }

  private isTreeTabsFlagEnabled() {
    return loadTimeData.getBoolean('isTreeTabsFlagEnabled');
  }

  private isHideVerticalTabCompletelyFlagEnabled() {
    return loadTimeData.getBoolean('isHideVerticalTabCompletelyFlagEnabled');
  }

  private isUpstreamVerticalTabsFeatureEnabled_() {
    return loadTimeData.getBoolean('isUpstreamVerticalTabsFeatureEnabled')
  }

  // Mirrors upstream's SettingsAppearancePageElement.showEverythingMenuToggle_()
  // (chrome/browser/resources/settings/appearance_page/appearance_page.ts).
  // will show toggle button for everything_menu.pinned_to_tabstrip, and it'll
  // show "Show saved tab groups button" item
  private showEverythingMenuToggle_() {
    return this.isUpstreamVerticalTabsFeatureEnabled_() &&
        !loadTimeData.getBoolean('showOrganizerPanelEnabled') &&
        loadTimeData.getBoolean('showEverythingMenuEnabled')
  }

  // "Float on mouse over" (auto-expand on hover) is forced on, and its
  // checkbox shown as checked and disabled, when there is no other way for
  // the user to expand collapsed vertical tabs: either because the vertical
  // tab strip is fully hidden when collapsed, or because the toggle button
  // used to expand/collapse it is hidden.
  private shouldForceFloatOnMouseOver_(
      hideCompletelyWhenCollapsed: boolean, showToggleButton: boolean) {
    return (this.isHideVerticalTabCompletelyFlagEnabled() &&
            hideCompletelyWhenCollapsed) ||
        !showToggleButton
  }

  private isScrollableHorizontalTabStripFlagEnabled() {
    return loadTimeData.getBoolean('isScrollableHorizontalTabStripEnabled');
  }
}

customElements.define(SettingsCruxAppearanceTabsElement.is, SettingsCruxAppearanceTabsElement)

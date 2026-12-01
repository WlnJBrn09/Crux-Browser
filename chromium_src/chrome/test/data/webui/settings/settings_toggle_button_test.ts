// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import './settings_toggle_button_test-chromium.js'

import type {SettingsToggleButtonElement} from 'chrome://settings/settings.js'
import {PrefService, PrefsBrowserProxy} from 'chrome://settings/settings.js'
import {
  assertEquals,
  assertFalse,
  assertTrue,
} from 'chrome://webui-test/chai_assert.js'
import {microtasksFinished} from 'chrome://webui-test/test_util.js'

import {TestPrefsBrowserProxy} from './test_prefs_browser_proxy.js'

// Upstream removed the top-level `prefs` object, so Crux pages bind their
// toggles by `pref-key`. Check that clicking one writes through to the
// backend.
suite('CruxSettingsToggleButtonPrefKey', () => {
  let prefsBrowserProxy: TestPrefsBrowserProxy
  let page: HTMLElement

  const initialPrefs = [
    {
      key: 'crux.google_login_default',
      type: chrome.settingsPrivate.PrefType.BOOLEAN,
      value: true,
    },
    {
      key: 'crux.shields.fb_embed_default',
      type: chrome.settingsPrivate.PrefType.BOOLEAN,
      value: true,
    },
    {
      key: 'crux.shields.twitter_embed_default',
      type: chrome.settingsPrivate.PrefType.BOOLEAN,
      value: true,
    },
    {
      key: 'crux.shields.linkedin_embed_default',
      type: chrome.settingsPrivate.PrefType.BOOLEAN,
      value: false,
    },
  ]

  setup(async () => {
    prefsBrowserProxy = new TestPrefsBrowserProxy(initialPrefs)
    PrefsBrowserProxy.setInstance(prefsBrowserProxy)

    PrefService.resetInstanceForTesting()
    await PrefService.getInstance().whenInitialized()

    document.body.replaceChildren()
    page = document.createElement('settings-social-blocking-page')
    document.body.appendChild(page)
    await microtasksFinished()
  })

  function getToggle(id: string): SettingsToggleButtonElement {
    const toggle =
        page.shadowRoot!.querySelector<SettingsToggleButtonElement>(`#${id}`)
    assertTrue(!!toggle)
    return toggle
  }

  test('toggle reflects its pref', () => {
    assertTrue(getToggle('fbEmbedControlType').checked)
    assertTrue(getToggle('twitterEmbedControlType').checked)
    assertFalse(getToggle('linkedInEmbedControlType').checked)
  })

  test('clicking a toggle writes its pref', async () => {
    const toggle = getToggle('fbEmbedControlType')
    assertTrue(toggle.checked)

    // Like upstream's pref-key suite, click the host: it toggles synchronously.
    toggle.click()
    assertFalse(toggle.checked)
    assertFalse(PrefService.getInstance()
                    .getPref<boolean>('crux.shields.fb_embed_default').value)
    const pref =
        await prefsBrowserProxy.getPref('crux.shields.fb_embed_default')
    assertEquals(false, pref.value)
  })

  test('pref changes update the toggle', async () => {
    const toggle = getToggle('linkedInEmbedControlType')
    assertFalse(toggle.checked)

    PrefService.getInstance().setPrefValue(
        'crux.shields.linkedin_embed_default', true)
    await microtasksFinished()
    assertTrue(toggle.checked)
  })
})

// Prefs that Crux's settings pages read when they render.
const B = chrome.settingsPrivate.PrefType.BOOLEAN
const N = chrome.settingsPrivate.PrefType.NUMBER
const S = chrome.settingsPrivate.PrefType.STRING

const pageInitialPrefs: Array<[string, chrome.settingsPrivate.PrefType,
                           boolean|number|string]> = [
  ['crux.ad_block.developer_mode', B, false],
  ['crux.ai_chat.context_menu_enabled', B, true],
  ['crux.ai_chat.tab_organization_enabled', B, true],
  ['crux.ai_chat.tab_organization_send_page_content', B, false],
  ['crux.crux_ads.sponsored.enabled', B, true],
  ['crux.crux_vpn.wireguard_enabled', B, false],
  ['crux.de_amp.enabled', B, true],
  ['crux.debounce.enabled', B, true],
  ['crux.enable_media_router_on_restart', B, false],
  ['crux.gcm.channel_status', B, false],
  ['crux.history_embeddings_enabled', B, false],
  ['crux.history.retention_days', N, 0],
  ['crux.psst.settings.enable_psst', B, true],
  ['crux.reduce_language', B, true],
  ['crux.request_otr.request_otr_action_option', N, 0],
  ['crux.shields.stats_badge_visible', B, true],
  ['crux.wallet.default_base_cryptocurrency', S, 'BTC'],
  ['crux.wallet.default_base_currency', S, 'USD'],
  ['crux.wallet.default_cardano_wallet', N, 0],
  ['crux.wallet.default_solana_wallet', N, 0],
  ['crux.wallet.default_wallet2', N, 0],
  ['crux.wallet.nft_discovery_enabled', B, false],
  ['crux.wallet.transaction_simulation_opt_in_status', N, 0],
  ['signin.allowed_on_next_startup', B, true],
  ['tor.onion_only_in_tor_windows', B, true],
  ['webrtc.ip_handling_policy', S, 'default'],
  ['crux.local_ai.on_device_speech_model_enabled', B, false],
  ['crux.shields.fb_embed_default', B, true],
]
const pagePrefObjects =
    pageInitialPrefs.map(([key, type, value]) => ({key, type, value}))

// Crux pages used to bind a computed `pref` object, which `settings-toggle-
// button` asserts against once it became Lit. Rendering each page surfaces
// those errors.
suite('CruxSettingsToggleButtonPagesRender', () => {
  const pages = [
    'settings-crux-data-collection-subpage',
    'settings-crux-default-extensions-page',
    'crux-extensions-v2-subpage',
    'settings-crux-leo-assistant-page',
    'settings-crux-personalization-options',
    'settings-crux-vpn-page',
    'settings-crux-tor-subpage',
    'settings-crux-wallet-page',
    'settings-default-crux-shields-page',
  ]

  setup(async () => {
    PrefsBrowserProxy.setInstance(new TestPrefsBrowserProxy(pagePrefObjects))
    PrefService.resetInstanceForTesting()
    await PrefService.getInstance().whenInitialized()
    document.body.replaceChildren()
  })

  for (const tag of pages) {
    test(`${tag} renders its toggles`, async function() {
      // Not every page is built on every platform (e.g. VPN on Linux).
      if (!customElements.get(tag)) {
        this.skip()
      }
      const page = document.createElement(tag)
      document.body.appendChild(page)
      await microtasksFinished()
      const toggles =
          page.shadowRoot!.querySelectorAll('settings-toggle-button')
      for (const toggle of toggles) {
        await toggle.updateComplete
      }
    })
  }
})

// Crux's Polymer pages `include="md-select"`, whose rules Crux overrides in
// chromium_src/chrome/browser/resources/settings_shared/md_select.css.
suite('CruxMdSelectStyle', () => {
  setup(async () => {
    PrefsBrowserProxy.setInstance(new TestPrefsBrowserProxy(pagePrefObjects))
    PrefService.resetInstanceForTesting()
    await PrefService.getInstance().whenInitialized()
    document.body.replaceChildren()
  })

  test('Polymer page selects use Crux\'s md-select style', async () => {
    const page = document.createElement('settings-default-crux-shields-page')
    document.body.appendChild(page)
    await microtasksFinished()

    const select =
        page.shadowRoot!.querySelector<HTMLSelectElement>('#adControlType')
    assertTrue(!!select)
    const style = getComputedStyle(select)
    // Crux's rules.
    assertEquals('base-select', style.appearance)
    assertEquals('none', style.backgroundImage)
    // Upstream's rules still apply underneath.
    assertEquals('pointer', style.cursor)
  })
})

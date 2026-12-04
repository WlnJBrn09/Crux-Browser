// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import './autofill_page_test-chromium.js'

import {
  AutofillManagerImpl,
  PaymentsManagerImpl,
} from 'chrome://settings/lazy_load.js'
import type {
  SettingsAutofillPageElement,
  SettingsToggleButtonElement,
} from 'chrome://settings/settings.js'
import {
  loadTimeData,
  MetricsBrowserProxyImpl,
  PasswordManagerImpl,
  PrefService,
  PrefsBrowserProxy,
  resetRouterForTesting,
} from 'chrome://settings/settings.js'
import {
  assertEquals,
  assertFalse,
  assertTrue,
} from 'chrome://webui-test/chai_assert.js'
import {microtasksFinished} from 'chrome://webui-test/test_util.js'

import {TestAutofillManager, TestPaymentsManager} from './autofill_fake_data.js'
import {TestMetricsBrowserProxy} from './test_metrics_browser_proxy.js'
import {TestPasswordManagerProxy} from './test_password_manager_proxy.js'
import {TestPrefsBrowserProxy} from './test_prefs_browser_proxy.js'

// Crux restyles the "Your saved info" page and adds to it with a
// lit_mangler and prototype wraps. Check the result, since the overrides apply
// silently if upstream changes the template.
suite('CruxAutofillPage', () => {
  let autofillPage: SettingsAutofillPageElement
  let prefsBrowserProxy: TestPrefsBrowserProxy

  suiteSetup(async () => {
    prefsBrowserProxy = new TestPrefsBrowserProxy([
      {
        key: 'signin.allowed_on_next_startup',
        type: chrome.settingsPrivate.PrefType.BOOLEAN,
        value: true,
      },
      {
        key: 'autofill.profile_enabled',
        type: chrome.settingsPrivate.PrefType.BOOLEAN,
        value: true,
      },
      {
        key: 'crux.autofill_private_windows',
        type: chrome.settingsPrivate.PrefType.BOOLEAN,
        value: false,
      },
    ])
    PrefsBrowserProxy.setInstance(prefsBrowserProxy)
    PrefService.resetInstanceForTesting()
    await PrefService.getInstance().whenInitialized()
  })

  async function createPage(
      overrides: {[key: string]: boolean|string} = {}) {
    loadTimeData.overrideValues(overrides)
    resetRouterForTesting()
    document.body.replaceChildren()
    autofillPage = document.createElement('settings-autofill-page')
    document.body.appendChild(autofillPage)
    await microtasksFinished()
  }

  function query<T extends HTMLElement = HTMLElement>(selector: string): T {
    const element = autofillPage.shadowRoot.querySelector<T>(selector)
    assertTrue(!!element, `couldn't find ${selector}`)
    return element
  }

  setup(async () => {
    AutofillManagerImpl.setInstance(new TestAutofillManager())
    PasswordManagerImpl.setInstance(new TestPasswordManagerProxy())
    PaymentsManagerImpl.setInstance(new TestPaymentsManager())
    MetricsBrowserProxyImpl.setInstance(new TestMetricsBrowserProxy())
    await createPage()
  })

  test('hides the page title, account card and Autofill AI rows', () => {
    for (const selector of [
      '#title',
      '#subtitle',
      'settings-account-card',
      '#identityManagerButton',
      '#travelManagerButton',
      'collapsible-autofill-settings-card',
    ]) {
      assertTrue(query(selector).hidden, `${selector} should be hidden`)
    }
  })

  test('hides the related services and Autofill AI sections', () => {
    // `display: flex` on <settings-section> wins over `hidden`.
    for (const selector of [
      'collapsible-autofill-settings-card',
      '#googleAccountButton',
    ]) {
      const section = query(selector).closest('settings-section')
      assertTrue(!!section)
      assertEquals('none', getComputedStyle(section).display)
    }
  })

  test('keeps the hidden cards upstream resolves as controls', () => {
    assertTrue(!!query('#passwordManagerButton'))
    assertEquals(
        query('#identityManagerButton'),
        autofillPage.getAssociatedControlFor('identityDocs'))
    assertEquals(
        query('#travelManagerButton'),
        autofillPage.getAssociatedControlFor('travel'))
  })

  test('the private windows toggle is the last row and writes its pref',
       async () => {
         const toggle = query<SettingsToggleButtonElement>(
             '#autofillPrivateWindowsToggle')
         assertEquals(
             toggle, query('.card-container').lastElementChild)
         assertEquals('crux.autofill_private_windows', toggle.prefKey)
         assertFalse(toggle.checked)

         toggle.click()
         await microtasksFinished()
         assertTrue(toggle.checked)
         const pref = await prefsBrowserProxy.getPref(
             'crux.autofill_private_windows')
         assertEquals(true, pref.value)
       })

  test('titles the page as a device-only Wallet', () => {
    assertEquals(
        loadTimeData.getString('cruxWalletTitle'),
        query('#autofillPageTitle').textContent!.trim())
    assertEquals(
        query('#cruxWalletSubtitle'),
        query('#autofillPageTitle').nextElementSibling)
  })
})

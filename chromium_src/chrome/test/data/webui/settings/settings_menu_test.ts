// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import './settings_menu_test-chromium.js'

import type {SettingsMenuElement} from 'chrome://settings/settings.js'
import {
  getTopLevelRoute,
  loadTimeData,
  resetPageVisibilityForTesting,
  resetRouterForTesting,
  routes,
} from 'chrome://settings/settings.js'
import {
  assertDeepEquals,
  assertEquals,
  assertFalse,
  assertTrue,
} from 'chrome://webui-test/chai_assert.js'
import {microtasksFinished} from 'chrome://webui-test/test_util.js'

// Crux rebuilds the menu with a lit_mangler. Check the result, since the
// override applies silently if upstream changes the template.
suite('CruxSettingsMenu', () => {
  let menu: SettingsMenuElement

  async function createMenu() {
    resetRouterForTesting()
    document.body.replaceChildren()
    menu = document.createElement('settings-menu')
    document.body.appendChild(menu)
    await microtasksFinished()
  }

  function getItem(id: string): HTMLElement|null {
    return menu.shadowRoot.querySelector<HTMLElement>(`a#${id}`)
  }

  setup(createMenu)

  teardown(() => {
    resetPageVisibilityForTesting()
  })

  test('items are grouped in order', () => {
    const entries = Array.from(menu.shadowRoot.querySelectorAll<HTMLElement>(
                                   '.crux-menu-group, [role=menuitem]'))
                        .map((item) => item.id)
    assertDeepEquals(
        [
          'groupYou', 'getStarted', 'profiles', 'autofill',
          'groupBrowsing', 'appearance', 'content', 'search', 'cruxMouse',
          'extensions',
          'groupPrivacy', 'shields', 'privacy',
          'groupGeneral', 'downloads', 'languages', 'accessibility', 'system',
          'reset',
          'about-menu',
        ],
        entries)
  })

  test('the Start page is the top level route', () => {
    assertEquals(routes.GET_STARTED, getTopLevelRoute())
  })

  test('removed items stay gone', () => {
    for (const id of ['performance', 'extensionsLink', 'people', 'ai',
                      'defaultBrowser', 'onStartup', 'origin', 'cruxSync',
                      'cruxWallet', 'leoAssistant']) {
      assertEquals(null, getItem(id), id)
    }
  })

  test('items point to their pages', () => {
    const hrefs: {[id: string]: string} = {
      getStarted: '/getStarted',
      profiles: '/profiles',
      autofill: '/autofill',
      content: '/cruxContent',
      shields: '/shields',
      extensions: '/extensions',
      system: '/system',
    }
    for (const [id, href] of Object.entries(hrefs)) {
      assertEquals(href, getItem(id)!.getAttribute('href'), id)
    }
  })

  test('items follow page visibility', async () => {
    const ids = ['getStarted', 'profiles', 'content', 'shields']
    resetPageVisibilityForTesting(
        Object.fromEntries(ids.map((id) => [id, false])))
    await createMenu()
    for (const id of ids) {
      assertTrue(getItem(id)!.hidden, `#${id} should be hidden`)
    }
    assertTrue(menu.shadowRoot.querySelector<HTMLElement>('#groupYou')!.hidden)

    resetPageVisibilityForTesting(
        Object.fromEntries(ids.map((id) => [id, true])))
    await createMenu()
    for (const id of ids) {
      assertFalse(getItem(id)!.hidden, `#${id} should be shown`)
    }
    assertFalse(
        menu.shadowRoot.querySelector<HTMLElement>('#groupYou')!.hidden)
  })

  test('About shows the product version', () => {
    const about = getItem('about-menu')!
    assertEquals('/help', about.getAttribute('href'))
    assertEquals(
        `v ${loadTimeData.getString('cruxProductVersion')}`,
        about.querySelector('.crux-about-menu-version')!.textContent.trim())
  })
})

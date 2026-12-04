// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import './settings_main_test-chromium.js'

import {routes} from 'chrome://settings/settings.js'
import {assertDeepEquals, assertEquals, assertTrue} from 'chrome://webui-test/chai_assert.js'
import {microtasksFinished} from 'chrome://webui-test/test_util.js'

// The Profiles page is Crux's own element, so nothing upstream exercises it.
suite('CruxProfilesPage', () => {
  let page: HTMLElement
  let sent: string[]
  const originalSend = chrome.send

  setup(async () => {
    sent = []
    chrome.send = (message: string, args?: unknown[]) => {
      if (message === 'openProfilePicker' || message === 'addProfile') {
        sent.push(message)
        return
      }
      originalSend(message, args)
    }
    document.body.replaceChildren()
    page = document.createElement('settings-crux-profiles-page')
    document.body.appendChild(page)
    await microtasksFinished()
  })

  teardown(() => {
    chrome.send = originalSend
  })

  function query(selector: string): HTMLElement {
    const element = page.shadowRoot!.querySelector<HTMLElement>(selector)
    assertTrue(!!element, `couldn't find ${selector}`)
    return element
  }

  test('the profile rows open the profile picker', () => {
    query('#addProfile').click()
    query('#switchProfile').click()
    assertDeepEquals(['addProfile', 'openProfilePicker'], sent)
  })

  test('the people page only offers local rows', () => {
    const people = query('settings-people-page').shadowRoot!
    assertTrue(!!people.querySelector('#edit-profile'))
    assertTrue(!!people.querySelector('#importDataDialogTrigger'))
    for (const id of ['sync-setup', 'google-services', 'account-subpage-row',
                      'manage-google-account']) {
      assertEquals(null, people.querySelector(`#${id}`), id)
    }
  })

  test('profile routes live under Profiles', () => {
    assertEquals(routes.PROFILES, routes.MANAGE_PROFILE.parent)
    assertEquals(routes.PROFILES, routes.IMPORT_DATA.parent)
    // The new tab settings are a view of the Start page.
    assertEquals(routes.GET_STARTED, routes.CRUX_NEW_TAB.parent)
  })
})

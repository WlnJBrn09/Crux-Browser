// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import {pageVisibility} from './br/page_visibility.js'
import {loadTimeData} from './i18n_setup.js'
import {SettingsRoutes} from './router.js'

export default function addCruxRoutes(r: Partial<SettingsRoutes>) {
  const isGuest = loadTimeData.getBoolean('isGuest')
  if (!r.BASIC) {
    console.error('[Settings] Routes: could not find BASIC page')
    return
  }
  if (pageVisibility.getStarted) {
    r.GET_STARTED = r.BASIC.createSection('/getStarted', 'getStarted')
    // The new tab page settings are a view of the Start page.
    r.CRUX_NEW_TAB = r.GET_STARTED.createChild('/newTab')
  }
  // Profiles are local to this device; there is no account or sync.
  if (pageVisibility.profiles) {
    r.PROFILES = r.BASIC.createSection('/profiles', 'profiles')
    r.MANAGE_PROFILE = r.PROFILES.createChild('/manageProfile')
    // Direct navigation to crux://settings/importData opens the dialog over
    // the Profiles page.
    r.IMPORT_DATA = r.PROFILES.createChild('/importData')
    r.IMPORT_DATA.isNavigableDialog = true
  }
  r.SHIELDS = r.BASIC.createSection('/shields', 'shields')
  r.SHIELDS_ADBLOCK = r.SHIELDS.createChild('/shields/filters')

  if (loadTimeData.getBoolean('areShortcutsSupported')) {
    if (r.SYSTEM) {
      r.SHORTCUTS = r.SYSTEM.createChild('/system/shortcuts')
    } else if (!isGuest) {
      console.error('[Settings] Routes: could not find SYSTEM page')
    }
  }

  r.EXTENSIONS = r.BASIC.createSection('/extensions', 'extensions')
  r.EXTENSIONS_V2 = r.EXTENSIONS.createChild('/extensions/v2')
  r.CRUX_MOUSE = r.BASIC.createSection('/cruxMouse', 'cruxMouse')

  if (pageVisibility.content) {
    r.CRUX_CONTENT = r.BASIC.createSection('/cruxContent', 'content')

    // Move fonts from APPEARANCE to CRUX_CONTENT
    if (r.FONTS) {
        delete r.FONTS
    }
    r.FONTS = r.CRUX_CONTENT.createChild('/fonts')
  }
  if (r.SEARCH) {
    r.DEFAULT_SEARCH = r.SEARCH.createChild('defaultSearch')
    r.DEFAULT_SEARCH.isNavigableDialog = true
    r.PRIVATE_SEARCH = r.SEARCH.createChild('privateSearch')
    r.PRIVATE_SEARCH.isNavigableDialog = true
  }
  if (r.SITE_SETTINGS) {
    r.SITE_SETTINGS_AUTOPLAY = r.SITE_SETTINGS.createChild('autoplay')
    const isGoogleSignInFeatureEnabled =
      loadTimeData.getBoolean('isGoogleSignInFeatureEnabled')
    if (isGoogleSignInFeatureEnabled) {
      r.SITE_SETTINGS_GOOGLE_SIGN_IN =
        r.SITE_SETTINGS.createChild('googleSignIn')
    }
    r.SITE_SETTINGS_SHIELDS_STATUS = r.SITE_SETTINGS.createChild('cruxShields')
    if (r.SITE_SETTINGS_ADS) {
      delete r.SITE_SETTINGS_ADS
    } else {
      console.error(
        '[Settings] could not find expected route site_settings_ads')
    }
    if (r.SITE_SETTINGS_AUTO_VERIFY) {
      delete r.SITE_SETTINGS_AUTO_VERIFY
    } else {
      console.error(
        '[Settings] could not find expected route site_settings_auto_verify')
    }
  } else if (!isGuest) {
    console.error('[Settings] Routes: could not find SITE_SETTINGS page')
  }
  // Autofill route is moved to advanced,
  // otherwise its sections won't show up when opened.
  if (r.AUTOFILL && r.ADVANCED) {
    r.AUTOFILL.parent = r.ADVANCED
  } else if (!isGuest) {
    console.error(
      '[Settings] Could not move autofill route to advanced route', r)
  }
  // Delete performance menu - system menu includes it instead.
  if (r.PERFORMANCE) {
    delete r.PERFORMANCE
  }
  // Delete storage access
  if (r.SITE_SETTINGS_STORAGE_ACCESS) {
    delete r.SITE_SETTINGS_STORAGE_ACCESS
  }
  if (r.SYNC) {
    delete r.SYNC
  }
  // Delete identity docs and travel autofill routes. Also remove their views in
  // autofill_page_index.html.ts.lit_mangler.ts.
  if (r.IDENTITY_DOCS) {
    delete r.IDENTITY_DOCS
  }
  if (r.TRAVEL) {
    delete r.TRAVEL
  }
  // Delete /syncSetup/advanced
  if (r.SYNC_ADVANCED) {
    delete r.SYNC_ADVANCED
  }
}

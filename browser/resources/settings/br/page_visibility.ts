/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import {loadTimeData} from 'chrome://resources/js/load_time_data.js'

import {
  pageVisibility as chromiumPageVisibility,
  resetPageVisibilityForTesting
} from '../page_visibility.js'

import type { PageVisibility } from '../page_visibility.js'

// Merge our interface additions with upstream's interface
declare module '../page_visibility.js' {
  export interface PageVisibility {
    cruxSync?: boolean
    cruxWallet?: boolean
    // <if expr="enable_containers">
    containers?: boolean
    // </if>
    // <if expr="enable_traffic_control">
    trafficControl?: boolean
    // </if>
    content?: boolean
    cruxMouse?: boolean
    getStarted?: boolean
    leoAssistant?: boolean
    leoPersonalization?: boolean
    leoModels?: boolean
    newTab?: boolean
    origin?: boolean
    playlist?: boolean
    shields?: boolean
    socialBlocking?: boolean
    // <if expr="enable_speedreader">
    speedreader?: boolean
    // </if>
    cruxTor?: boolean,
    emailAliases?: boolean
  }
}

const alwaysTrue = {
  get: () => true
}

const alwaysTrueProxy = new Proxy({}, alwaysTrue)

function getPageVisibility () {
  // Use Chromium value defined in page_visibility.ts in guest mode
  // which hides most sections, and add Crux sections to hide.
  if (loadTimeData.getBoolean('isGuest')) {
    // Hide appropriate crux sections as well as chromium ones
    return {
      ...chromiumPageVisibility,
      cruxSync: false,
      cruxWallet: false,
      // <if expr="enable_containers">
      containers: false,
      // </if>
      // <if expr="enable_traffic_control">
      trafficControl: false,
      // </if>
      content: false,
      cruxMouse: false,
      getStarted: false,
      leoAssistant: false,
      leoPersonalization: false,
      leoModels: false,
      newTab: false,
      origin: false,
      playlist: false,
      shields: true,
      socialBlocking: true,
      // <if expr="enable_speedreader">
      speedreader: false,
      // </if>
      cruxTor: false,
      emailAliases: false,
    }
  }
  // We need to specify values for every attribute in pageVisibility instead of
  // only overriding specific attributes here because Chromium does not
  // explicitly define pageVisibility in page_visibility.ts since Polymer only
  // notifies after a property is set.
  // Use proxy objects here so we only need to write out the attributes we
  // would like to hide.
  // See crux/browser/resources/settings/br/basic_page.ts for Crux's list,
  // and chrome/browser/resources/settings/page_visibility.ts for Chromium's list.
  const staticProps = {
    // future-proof chromium actually defining something,
    ...chromiumPageVisibility,
    // overrides
    ai: false,
    people: false,
    defaultBrowser: false,
    onStartup: false,
    appearance: alwaysTrueProxy,
    privacy: alwaysTrueProxy,
    // custom properties
    cruxSync: !loadTimeData.getBoolean('isSyncDisabled'),
    // <if expr="enable_crux_wallet">
    cruxWallet: loadTimeData.getBoolean('isCruxWalletAllowed'),
    // </if>
    // <if expr="not enable_crux_wallet">
    cruxWallet: false,
    // </if>
    // <if expr="enable_ai_chat">
    leoAssistant: loadTimeData.getBoolean('isLeoAssistantAllowed'),
    leoPersonalization: loadTimeData.getBoolean('isLeoAssistantAllowed'),
    leoModels: loadTimeData.getBoolean('isLeoAssistantAllowed'),
    // </if>
    // <if expr="not enable_ai_chat">
    leoAssistant: false,
    // </if>
    // <if expr="enable_containers">
    containers: loadTimeData.getBoolean('isContainersEnabled'),
    // </if>
    // <if expr="enable_traffic_control">
    trafficControl: loadTimeData.getBoolean('isTrafficControlEnabled'),
    // </if>
    content: alwaysTrueProxy,
    playlist: loadTimeData.getBoolean('isPlaylistFeatureEnabled') &&
              !loadTimeData.getBoolean('isPlaylistDisabledByPolicy'),
    // <if expr="enable_speedreader">
    speedreader: loadTimeData.getBoolean('isSpeedreaderAllowed'),
    // </if>
    // <if expr="enable_tor">
    cruxTor: !loadTimeData.getBoolean('cruxTorDisabledByPolicy') ||
              loadTimeData.getBoolean('shouldExposeElementsForTesting'),
    // </if>
    // <if expr="enable_email_aliases">
    emailAliases: loadTimeData.getBoolean('isEmailAliasesEnabled'),
    // </if>
    origin: loadTimeData.getBoolean('isCruxOriginPurchased') &&
            !loadTimeData.getBoolean('isCruxOriginBrandedBuild'),
  }
  // Proxy so we can respond to any other property
  return new Proxy(staticProps, {
    get: function(target, prop) {
      if (prop in target) {
        return target[prop as keyof Object]
      }
      // default to allow, like chromium
      return true
    }
  })
}

// Provide an export in case our overrides want to explicitly import this
// override. Even though we are modifying chromium's override, the es module
// eval timing may result in the unoverridden value being obtained.
export const pageVisibility = getPageVisibility()
resetPageVisibilityForTesting(pageVisibility as PageVisibility)

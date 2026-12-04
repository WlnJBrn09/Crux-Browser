// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { mangle } from 'lit_mangler'

const getById = (root: DocumentFragment, id: string) => {
  const element = root.getElementById(id)
  if (!element) {
    throw new Error(`[Settings] Menu: couldn't find #${id}`)
  }
  return element
}

const hiddenIf = (visibilityKey: string) =>
  `?hidden="\${this.shouldHideMenuItem_(this.pageVisibility_?.${visibilityKey})}"`

// A menu item shown according to `pageVisibility`, with the same markup as
// upstream's items.
const menuItem = (
  id: string,
  href: string,
  icon: string,
  title: string,
  visibilityKey: string | null = id,
  extraAttributes = '',
) =>
  `<a role="menuitem" id="${id}" href="${href}" class="cr-nav-menu-item"
      ${visibilityKey ? hiddenIf(visibilityKey) : ''} ${extraAttributes}>
    <cr-icon icon="${icon}"></cr-icon>
    <span class="menu-label">$i18n{${title}}</span>
    <cr-ripple></cr-ripple>
  </a>`

// A group heading. cr-menu-selector only selects anchors, so headings are
// skipped by selection and keyboard navigation.
const group = (id: string, title: string, hidden = '') =>
  `<div class="crux-menu-group" id="${id}" role="presentation" ${hidden}>
    $i18n{${title}}
  </div>`

// Crux groups its pages by what they are about, rather than upstream's flat
// list with an advanced section. Upstream's items are replaced outright: some
// sit in nested templates that can't be moved, and the nested templates are
// dropped with them. The ids and hrefs upstream's element relies on (#autofill
// for its click metric, #about-menu, the hrefs for selection) are kept.
mangle((root) => {
  const menu = getById(root, 'menu')
  // Mangling happens at build time, over the template shipped with the
  // browser, so there is no untrusted input to sanitize here.
  // eslint-disable-next-line no-unsanitized/property
  menu.innerHTML =
    group('groupYou', 'cruxMenuGroupYou',
          `?hidden="\${this.shouldHideMenuItem_(
              this.pageVisibility_?.getStarted) &&
              this.shouldHideMenuItem_(this.pageVisibility_?.profiles)}"`)
    + menuItem('getStarted', '/getStarted', 'browser-home',
               'cruxStartPageTitle')
    + menuItem('profiles', '/profiles', 'user-accounts', 'cruxProfilesTitle')
    + menuItem('autofill', '/autofill', 'credit-card', 'cruxWalletTitle',
               'yourSavedInfo', '@click="${this.onAutofillClick_}"')

    + group('groupBrowsing', 'cruxMenuGroupBrowsing')
    + menuItem('appearance', '/appearance', 'themes', 'appearancePageTitle')
    + menuItem('content', '/cruxContent', 'window-content',
               'contentSettingsContentSection')
    + menuItem('search', '/search', 'search', 'searchPageTitle', null)
    + menuItem('cruxMouse', '/cruxMouse', 'mouse-two-buttons',
               'cruxMouseTitle')
    + menuItem('extensions', '/extensions', 'browser-extensions',
               'cruxDefaultExtensions')

    + group('groupPrivacy', 'cruxMenuGroupPrivacy')
    + menuItem('shields', '/shields', 'shield-done', 'cruxShieldsTitle')
    + menuItem('privacy', '/privacy', 'lock', 'privacyPageTitle')

    + group('groupGeneral', 'cruxMenuGroupGeneral')
    + menuItem('downloads', '/downloads', 'download', 'downloadsPageTitle')
    + menuItem('languages', '/languages', 'product-translate',
               'languagesPageTitle')
    + menuItem('accessibility', '/accessibility', 'eye-on', 'a11yPageTitle',
               'a11y')
    + menuItem('system', '/system', 'cpu-chip', 'systemPageTitle')
    + menuItem('reset', '/reset', 'refresh', 'resetPageTitle')

    // The version sits under the About link.
    + `<a role="menuitem" id="about-menu" href="/help">
        <div class="crux-about-graphic">
          <img srcset="chrome://theme/current-channel-logo@1x,
                       chrome://theme/current-channel-logo@2x 2x"
              width="20px" height="20px">
        </div>
        <div class="crux-about-meta">
          <span class="crux-about-item crux-about-menu-link-text">
            $i18n{aboutPageTitle}</span>
          <span class="crux-about-item crux-about-menu-version">
            v $i18n{cruxProductVersion}</span>
        </div>
      </a>`
}, (t) => t.text.includes('id="menu"'))

// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { mangle, mangleAll } from 'lit_mangler'

const getById = (root: DocumentFragment, id: string) => {
  const element = root.getElementById(id)
  if (!element) {
    throw new Error(`[Settings] Menu: couldn't find #${id}`)
  }
  return element
}

// Crux's menu items are shown according to `pageVisibility`, with the same
// markup as upstream's items. `id` doubles as the page visibility key.
const menuItem = (
  id: string,
  href: string,
  icon: string,
  title: string,
  visibilityKey: string = id,
) =>
  `<a role="menuitem" id="${id}" href="${href}" class="cr-nav-menu-item"
      ?hidden="\${this.shouldHideMenuItem_(
          this.pageVisibility_?.${visibilityKey})}">
    <cr-icon icon="${icon}"></cr-icon>
    <span class="menu-label">$i18n{${title}}</span>
    <cr-ripple></cr-ripple>
  </a>`

// Mangling happens at build time, over the template shipped with the browser,
// so there is no untrusted input to sanitize here.
const insertAfter = (element: Element, html: string) =>
  // eslint-disable-next-line no-unsanitized/method
  element.insertAdjacentHTML('afterend', html)

mangle((root) => {
  // Performance lives under System instead.
  getById(root, 'performance').remove()

  // Get Started and Origin lead the menu, then Appearance, Content, Shields and
  // Privacy. Upstream's People and Home items sit in nested templates, and
  // Crux hides People.
  // eslint-disable-next-line no-unsanitized/method
  getById(root, 'menu').insertAdjacentHTML('afterbegin',
    menuItem('getStarted', '/getStarted', 'rocket', 'cruxGetStartedTitle')
    + menuItem('origin', '/origin', 'product-origin', 'cruxOriginTitle'))

  const appearance = getById(root, 'appearance')
  getById(root, 'origin').after(appearance)
  insertAfter(appearance,
    menuItem('content', '/cruxContent', 'window-content',
             'contentSettingsContentSection')
    + menuItem('shields', '/shields', 'shield-done', 'cruxShieldsTitle')
    + menuItem('cruxMouse', '/cruxMouse', 'mouse-two-buttons',
               'cruxMouseTitle'))

  getById(root, 'cruxMouse').after(getById(root, 'privacy'))

  // Web3 and Leo are hidden by `pageVisibility` when disallowed.
  insertAfter(getById(root, 'privacy'),
    menuItem('cruxWallet', '/web3', 'crypto-wallets', 'cruxWeb3')
    + menuItem('leoAssistant', '/leo-ai', 'leo-chat', 'leoAssistant')
    + menuItem('cruxSync', '/cruxSync', 'product-sync', 'cruxSync'))

  // Search and Extensions follow Sync. Upstream's Search items are removed
  // below.
  insertAfter(getById(root, 'cruxSync'),
    `<a role="menuitem" id="search" href="/search" class="cr-nav-menu-item">
      <cr-icon icon="settings:search"></cr-icon>
      <span class="menu-label">$i18n{searchPageTitle}</span>
      <cr-ripple></cr-ripple>
    </a>`
    + menuItem('extensions', '/extensions', 'browser-extensions',
               'cruxDefaultExtensions'))

  // Autofill is an advanced setting.
  getById(root, 'languages').before(getById(root, 'autofill'))

  getById(root, 'extensionsLink').remove()

  // Show the version under the About link.
  const about = getById(root, 'about-menu')
  about.insertAdjacentHTML('afterend',
    `<a role="menuitem" id="about-menu" href="/help">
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
    </a>`)
  about.remove()
})

// Upstream places Search in one of two nested templates, depending on
// `settingsRefresh2026Enabled_`; Crux shows it after Sync either way.
mangleAll(
  (root) => getById(root, 'search').remove(),
  (t) => t.text.trimStart().startsWith('<a role="menuitem" id="search"'),
)

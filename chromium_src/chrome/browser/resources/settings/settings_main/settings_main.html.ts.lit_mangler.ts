// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { mangle } from 'lit_mangler'

const getById = (root: DocumentFragment, id: string) => {
  const element = root.getElementById(id)
  if (!element) {
    throw new Error(`[Settings] Main: couldn't find #${id}`)
  }
  return element
}

// A view shown according to `pageVisibility`, with the same markup as
// upstream's views.
const view = (
  id: string,
  visibilityKey: string,
  route: string,
  element: string,
  className = '',
) =>
  `\${this.showPage_(this.pageVisibility_?.${visibilityKey}) ? html\`
    <div slot="view" id="${id}">
      \${this.renderPlugin_(this.routes_.${route}) ? html\`
        <${element}${className ? ` class="${className}"` : ''} ?in-search-mode="\${this.inSearchMode_}"></${element}>
      \` : ''}
    </div>
  \` : ''}`

// Performance lives under System instead.
mangle(
  (root) => getById(root, 'performance').remove(),
  (t) => t.text.includes('id="performance"'),
)

mangle((root) => {
  const switcher = getById(root, 'switcher')
  // Web3 and Leo are hidden by `pageVisibility` when disallowed.
  // eslint-disable-next-line no-unsanitized/method
  switcher.insertAdjacentHTML('beforeend',
    view('getStarted', 'getStarted', 'GET_STARTED',
         'settings-getting-started-page-index')
    // Origin has no view manager of its own (unlike the other page indexes,
    // which set this class on theirs), so the host has to be centered/capped.
    + view('origin', 'origin', 'ORIGIN', 'settings-crux-origin-page',
           'cr-centered-card-container')
    + view('content', 'content', 'CRUX_CONTENT',
           'settings-crux-content-page-index')
    + view('shields', 'shields', 'SHIELDS', 'settings-shields-page-index')
    + view('cruxMouse', 'cruxMouse', 'CRUX_MOUSE', 'settings-crux-mouse-page',
           'cr-centered-card-container')
    + view('web3', 'cruxWallet', 'CRUX_WEB3', 'settings-wallet-page-index')
    + view('leoAssistant', 'leoAssistant', 'CRUX_LEO_ASSISTANT',
           'settings-crux-leo-assistant-page-index')
    + view('cruxSync', 'cruxSync', 'CRUX_SYNC',
           'settings-crux-sync-page-index'))

  // Extensions has no route of its own to wait for, so it always renders.
  switcher.insertAdjacentHTML('beforeend',
    `\${this.showPage_(this.pageVisibility_?.extensions) ? html\`
      <div slot="view" id="extensions">
        <settings-crux-extensions-page-index
            ?in-search-mode="\${this.inSearchMode_}">
        </settings-crux-extensions-page-index>
      </div>
    \` : ''}`)
}, (t) => t.text.includes('id="switcher"'))

// Upstream doesn't have sub pages for System.
mangle((root) => {
  const systemPage = root.querySelector('settings-system-page')
  if (!systemPage) {
    throw new Error(`[Settings] Main: couldn't find settings-system-page`)
  }
  systemPage.replaceWith(
    root.ownerDocument.createElement('settings-crux-system-page-index'))
}, (t) => t.text.includes('<settings-system-page>'))

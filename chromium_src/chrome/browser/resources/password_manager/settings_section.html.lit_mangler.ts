// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { mangle } from 'lit_mangler'

mangle((root) => {
  const passwordToggle = root.querySelector('#passwordToggle')
  if (!passwordToggle) {
    throw new Error(
      `[Crux Password Manager Overrides] Could not find '#passwordToggle'`,
    )
  }
  // Keep the "controlled by extension" row that follows '#passwordToggle'
  // directly under it. Password manager extensions such as Bitwarden take
  // control of that pref, which is exactly when the toggle below is useful,
  // so inserting between the two would attribute the row to the wrong toggle.
  const indicator = passwordToggle.nextSibling
  if (!indicator || !indicator.textContent?.includes('.extensionId')) {
    throw new Error(
      `[Crux Password Manager Overrides] Could not find the extension `
        + `indicator after '#passwordToggle'`,
    )
  }
  // Toggle that gates Crux's built-in password autofill/save via the
  // crux.password_manager.fill_enabled pref. Turning it off suppresses both
  // the fill dropdown and the "offer to save password" prompt, so users of a
  // third-party password manager don't get two competing suggestions.
  const cruxFillToggle = root.ownerDocument.createElement('template')
  cruxFillToggle.innerHTML = `
  <pref-toggle-button id="cruxFillToggle" class="hr"
      label="$i18n{cruxPasswordManagerFillLabel}"
      sub-label="$i18n{cruxPasswordManagerFillSubLabel}"
      pref-key="crux.password_manager.fill_enabled">
  </pref-toggle-button>`
  indicator.after(cruxFillToggle.content)
})

// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { mangle } from 'lit_mangler'

mangle(
  (element) => {
    const name = element.querySelector('#name-and-version')
    if (!name) {
      throw new Error(
        '[Crux Extensions Overrides] '
          + 'Could not find element. Has the ID changed?',
      )
    }
    name.insertAdjacentHTML(
      'afterend',
      `<div ?hidden="\${!this.isCruxHosted_(this.data.id)}"
            class="crux-hosted">
          \$i18n{cruxHosted}
       </div>`,
    )
  },
  (t) => t.text.includes('id="name-and-version"'),
)

mangle(
  (element) => {
    const warning = element.querySelector('#blocklisted-warning')
    if (!warning) {
      throw new Error(
        '[Crux Extensions Overrides] '
          + 'Could not find #blocklisted-warning. Has the ID changed?',
      )
    }
    warning.insertAdjacentHTML(
      'afterend',
      `<a id="crux-socket-learn-more" target="_blank"
          ?hidden="\${!this.isFlaggedBySocket_(this.data.blocklistText)}"
          href="$i18n{cruxBlocklistedMalwareSocketLearnMoreUrl}"
          aria-label="$i18n{cruxBlocklistedMalwareSocketLearnMore}">
        $i18n{learnMore}
      </a>`,
    )
  },
  (t) => t.text.includes('id="blocklisted-warning"'),
)

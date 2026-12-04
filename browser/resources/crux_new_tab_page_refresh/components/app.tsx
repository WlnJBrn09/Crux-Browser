/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import * as React from 'react'
import Icon from '@brave/nala/react/icon'

import { SearchBox } from './search/search_box'
import { Background } from './background/background'
import { SettingsModal, SettingsView } from './settings/settings_modal'
import { TopSites } from './top_sites/top_sites'
import { Clock } from './common/clock'
import { useSearchLayoutReady } from './app_layout_ready'
import { getString, StringKey } from '../lib/strings'

import { style } from './app.style'

const SHORTCUTS: ReadonlyArray<{ keys: string; labelKey: StringKey }> = [
  { keys: 'Ctrl+Alt+Space', labelKey: S.NEW_TAB_CRUX_SHORTCUT_COMMANDS },
  { keys: 'Ctrl+L', labelKey: S.NEW_TAB_CRUX_SHORTCUT_URL },
  { keys: 'Ctrl+Alt+T', labelKey: S.NEW_TAB_CRUX_SHORTCUT_SPLIT },
  { keys: 'Ctrl+Alt+V', labelKey: S.NEW_TAB_CRUX_SHORTCUT_TABS },
]

export function App() {
  const searchLayoutReady = useSearchLayoutReady()
  const [settingsView, setSettingsView] = React.useState<SettingsView | null>(
    null,
  )

  React.useEffect(() => {
    const params = new URLSearchParams(location.search)
    const settingsArg = params.get('openSettings')
    if (settingsArg === null) {
      return
    }
    setSettingsView('background')
    history.pushState(null, '', '/')
  }, [])

  return (
    <div data-css-scope={style.scope}>
      <Background />
      <main className='zen-canvas allow-background-pointer-events'>
        <button
          className='settings'
          aria-label={getString(S.NEW_TAB_CRUX_SETTINGS_ARIA_LABEL)}
          onClick={() => setSettingsView('background')}
        >
          <Icon name='settings' />
        </button>

        <section className='focus-stack'>
          <button
            className='clock'
            onClick={() => setSettingsView('clock')}
          >
            <Clock />
          </button>

          <div className='searchbox-container'>
            {searchLayoutReady && (
              <SearchBox showSearchSettings={() => setSettingsView('search')} />
            )}
          </div>

          <nav
            className='shortcut-bar'
            aria-label={getString(S.NEW_TAB_CRUX_SHORTCUTS_ARIA_LABEL)}
          >
            {SHORTCUTS.map((item) => (
              <span
                key={item.keys}
                className='shortcut-item'
              >
                <kbd>{item.keys}</kbd>
                <span>{getString(item.labelKey)}</span>
              </span>
            ))}
          </nav>

          <div className='topsites-container'>
            <TopSites />
          </div>
        </section>
      </main>
      <SettingsModal
        isOpen={settingsView !== null}
        initialView={settingsView}
        onClose={() => setSettingsView(null)}
      />
    </div>
  )
}

// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import '../common/strings'

import * as React from 'react'
import { createRoot } from 'react-dom/client'
import { Provider } from 'react-redux'
import { initLocale } from 'crux-ui'
import { BrowserRouter } from 'react-router-dom'
import StyledComponentsProvider from '$web-common/StyledComponentsProvider'

// assets
import faveiconUrl from '../assets/svg-icons/crux-icon.svg'

// utils
import { loadTimeData } from '../../common/loadTimeData'
import {
  runLocalStorageMigrations, //
} from '../common/constants/local-storage-keys'

// redux
import * as WalletActions from '../common/actions/wallet_actions'
import { store } from './store'
import { ensureSnapHostFrame } from '../common/snap/snap_host_frame'

// components
import CruxCoreThemeProvider from '../../common/CruxCoreThemeProvider'
import Container from './container'

// style
import walletDarkTheme from '../theme/wallet-dark'
import walletLightTheme from '../theme/wallet-light'
import 'emptykit.css'

import { setIconBasePath } from '@brave/nala/react/icon'
setIconBasePath('chrome://resources/crux-icons')

function App() {
  React.useEffect(() => {
    /** Sets FAVICON for Wallet Pages */
    let link: HTMLLinkElement = document.querySelector("link[rel~='icon']")!
    if (!link) {
      link = document.createElement('link')
      link.rel = 'icon'
      document.getElementsByTagName('head')[0].appendChild(link)
    }
    link.href = faveiconUrl
  }, [])

  React.useEffect(() => {
    runLocalStorageMigrations()
  }, [])

  return (
    <Provider store={store}>
      <BrowserRouter>
        <CruxCoreThemeProvider
          dark={walletDarkTheme}
          light={walletLightTheme}
        >
          <Container />
        </CruxCoreThemeProvider>
      </BrowserRouter>
    </Provider>
  )
}

function initialize() {
  initLocale(loadTimeData.data_)
  const root = createRoot(document.getElementById('root')!)
  root.render(
    <StyledComponentsProvider>
      <App />
    </StyledComponentsProvider>,
  )
  store.dispatch(WalletActions.initialize())

  if (loadTimeData.getBoolean('isSnapEnabled')) {
    ensureSnapHostFrame()
  }
}

document.addEventListener('DOMContentLoaded', initialize)

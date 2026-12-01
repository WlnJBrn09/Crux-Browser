// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'
import { createRoot } from 'react-dom/client'
import { Provider } from 'react-redux'
import { initLocale } from 'crux-ui'
import { setIconBasePath } from '@brave/nala/react/icon'
import StyledComponentsProvider from '$web-common/StyledComponentsProvider'

import './strings'

import { loadTimeData } from '../../../common/loadTimeData'
import CruxCoreThemeProvider from '../../../common/CruxCoreThemeProvider'
import vpnDarkTheme from './theme/vpn-dark'
import vpnLightTheme from './theme/vpn-light'
import Container from './container'
import store from './state/store'
import getPanelBrowserAPI from './api/panel_browser_api'

setIconBasePath('//resources/crux-icons')

function App () {
  React.useEffect(() => {
    getPanelBrowserAPI().panelHandler.showUI()

    const onVisibilityChange = () => {
      if (document.visibilityState === 'visible') {
        getPanelBrowserAPI().panelHandler.showUI()
      }
    }

    document.addEventListener('visibilitychange', onVisibilityChange)

    return () => {
      document.removeEventListener('visibilitychange', onVisibilityChange)
    }
  }, [])

  return (
    <Provider store={store}>
      <CruxCoreThemeProvider
        dark={vpnDarkTheme}
        light={vpnLightTheme}
      >
        <Container />
      </CruxCoreThemeProvider>
    </Provider>
  )
}

function initialize () {
  initLocale(loadTimeData.data_)
  const root = createRoot(document.getElementById('mountPoint')!)
  root.render(
    <StyledComponentsProvider>
      <App />
    </StyledComponentsProvider>,
  )
}

document.addEventListener('DOMContentLoaded', initialize)

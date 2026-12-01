// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'
import { createRoot } from 'react-dom/client'
import { initLocale } from 'crux-ui'
import { ToolbarWrapperStyles } from './style'
import StyledComponentsProvider from '$web-common/StyledComponentsProvider'

import { loadTimeData } from '../../../common/loadTimeData'
import CruxCoreThemeProvider from '../../../common/CruxCoreThemeProvider'
import Toolbar from './components/toolbar'

import { setIconBasePath } from '@brave/nala/react/icon'

setIconBasePath('//resources/crux-icons')

function App () {
  return (
    <CruxCoreThemeProvider>
      <ToolbarWrapperStyles>
        <Toolbar />
      </ToolbarWrapperStyles>
    </CruxCoreThemeProvider>
  )
}

function initialize () {
  initLocale(loadTimeData.data_)
  createRoot(document.getElementById('mountPoint')!).render(
    <StyledComponentsProvider>
      <App />
    </StyledComponentsProvider>
  )
}

document.addEventListener('DOMContentLoaded', initialize)

// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'
import { createRoot } from 'react-dom/client'
import StyledComponentsProvider from '$web-common/StyledComponentsProvider'
import { App } from './components/app'
import * as CruxOriginMojom from 'gen/crux/components/crux_origin/mojom/crux_origin_startup.mojom-webui.js'
import { loadTimeData } from '$web-common/loadTimeData'
import './strings'

const handler = CruxOriginMojom.CruxOriginStartupHandler.getRemote()
const isLinuxFreeEligible = loadTimeData.getBoolean('isLinuxFreeEligible')

createRoot(document.getElementById('root')!).render(
  <StyledComponentsProvider>
    <App
      handler={handler}
      isLinuxFreeEligible={isLinuxFreeEligible}
    />
  </StyledComponentsProvider>,
)

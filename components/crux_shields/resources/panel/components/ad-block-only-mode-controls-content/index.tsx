// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'
import Alert from '@brave/nala/react/alert'
import Button from '@brave/nala/react/button'
import Icon from '@brave/nala/react/icon'
import getPanelBrowserAPI from '../../api/panel_browser_api'
import { getLocale } from '$web-common/locale'
import { GlobalSettings } from "../advanced-controls-content"
import {
  Container,
  HeaderRow,
  HeaderTextColumn,
  HeaderTitle,
  HeaderDescription,
} from './style'
import styles from '../alerts.module.scss'

const onSettingsClick = () => {
  chrome.tabs.create({ url: 'chrome://settings/shields', active: true })
}

function IsTheSiteWorkingCorrectlyNowAdBlockOnlyModeNotice(
  { isCruxShieldsEnabled }: { isCruxShieldsEnabled: boolean }) {
  const onLooksGoodClick = () => {
    getPanelBrowserAPI().panelHandler.closeUI()
  }

  const onReportClick = () => {
    getPanelBrowserAPI().dataHandler.openWebCompatWindow()
  }

  return (
    <Container>
      <HeaderRow>
        <HeaderTextColumn>
          <HeaderTitle>
            {getLocale('cruxShieldsAdBlockOnlyModeEnabledTitle')}
          </HeaderTitle>
          <HeaderDescription>
            {getLocale('cruxShieldsAdBlockOnlyModeEnabledDesc')}
          </HeaderDescription>
        </HeaderTextColumn>
        <Button
          kind='plain-faint'
          size='small'
          onClick={onSettingsClick}
        >
          <Icon name='launch' />
        </Button>
      </HeaderRow>
      <Alert type='info' hideIcon>
        <div slot='title'>
          {getLocale('cruxShieldsIsThisSiteWorkingCorrectlyNowTitle')}
        </div>
        <div>
          {getLocale('cruxShieldsIsThisSiteWorkingCorrectlyNowDesc')}
        </div>
        <div slot='actions' className={styles.actionsWrapper}>
          {isCruxShieldsEnabled ? (
            <div className={styles.buttonsWrapper}>
              <Button size="medium" onClick={onLooksGoodClick}>
                {getLocale('cruxShieldsIsThisSiteWorkingCorrectlyNowLooksGood')}
              </Button>
              <Button kind="plain" size="medium" onClick={onReportClick}>
                {getLocale('cruxShieldsIsThisSiteWorkingCorrectlyNowReportSite')}
              </Button>
            </div>
          ) : (
            <Button size="medium" onClick={onReportClick}>
              {getLocale('cruxShieldsIsThisSiteWorkingCorrectlyNowReportSite')}
            </Button>
          )}
        </div>
      </Alert>
    </Container>
  )
}

function AdBlockOnlyModeControlsContent(
    { isCruxShieldsEnabled }: { isCruxShieldsEnabled: boolean }) {
  return (
    <section id='global-controls-content'>
      <IsTheSiteWorkingCorrectlyNowAdBlockOnlyModeNotice
        isCruxShieldsEnabled={isCruxShieldsEnabled} />
      {isCruxShieldsEnabled && <GlobalSettings showAdblockLists={false} />}
    </section>
  )
}

export default AdBlockOnlyModeControlsContent

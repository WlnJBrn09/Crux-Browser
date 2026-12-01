// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'

import {
  SettingsContent,
  SettingsFeatureBody,
  SettingsTitle,
} from '../../components/default'

import Navigation from '@brave/nala/react/navigation'
import NavigationItem from '@brave/nala/react/navigationItem'
import NavigationMenu from '@brave/nala/react/navigationMenu'

import { getLocale } from '$web-common/locale'
import { useCruxNews } from '../../../crux_news/browser/resources/shared/Context'
import { loadTimeData } from '$web-common/loadTimeData'
import Dialog from '@brave/nala/react/dialog'

import styled from 'styled-components'

// Tabs
const BackgroundImageSettings = React.lazy(() => import('./settings/backgroundImage'))
const CruxStatsSettings = React.lazy(() => import('./settings/cruxStats'))
const TopSitesSettings = React.lazy(() => import('./settings/topSites'))
const ClockSettings = React.lazy(() => import('./settings/clock'))
const CardsSettings = React.lazy(() => import('./settings/cards'))
const SearchSettings = React.lazy(() => import('./settings/search'))

export const SettingsDialog = styled(Dialog)`
  --leo-dialog-width: 720px;
  --leo-dialog-padding: 24px 24px 0 24px;
`

const Sidebar = styled(Navigation)`
  /* normalize against SettingsMenu default padding */
  margin-inline-start: -24px;
`

const SidebarItem = styled(NavigationItem)`
  text-transform: capitalize;
`

export interface Props {
  newTabData: NewTab.State
  textDirection: string
  showSettingsMenu: boolean
  featureCustomBackgroundEnabled: boolean
  onClose: () => void
  toggleShowBackgroundImage: () => void
  toggleShowTopSites: () => void
  setMostVisitedSettings: (show: boolean, customize: boolean) => void
  toggleShowRewards: () => void
  toggleShowCruxTalk: () => void
  toggleBrandedWallpaperOptIn: () => void
  toggleCards: (show: boolean) => void
  chooseNewCustomImageBackground: () => void
  setCustomImageBackground: (selectedBackground: string) => void
  removeCustomImageBackground: (background: string) => void
  setCruxBackground: (selectedBackground: string) => void
  setColorBackground: (color: string, useRandomColor: boolean) => void
  onEnableRewards: () => void
  showBackgroundImage: boolean
  showTopSites: boolean
  customLinksEnabled: boolean
  brandedWallpaperOptIn: boolean
  allowBackgroundCustomization: boolean
  showRewards: boolean
  showCruxTalk: boolean
  cruxRewardsSupported: boolean
  cruxTalkSupported: boolean
  setActiveTab?: TabType
  cardsHidden: boolean
}

export enum TabType {
  BackgroundImage = 'backgroundImage',
  CruxStats = 'cruxStats',
  TopSites = 'topSites',
  CruxNews = 'cruxNews',
  Clock = 'clock',
  Cards = 'cards',
  Search = 'search'
}

const tabTypes = Object.values(TabType)

type TabMap<T> = { [P in TabType]: T }
const tabIcons: TabMap<string> = {
  [TabType.BackgroundImage]: 'image',
  [TabType.CruxNews]: 'rss',
  [TabType.CruxStats]: 'bar-chart',
  [TabType.Clock]: 'clock',
  [TabType.TopSites]: 'window-content',
  [TabType.Cards]: 'browser-ntp-widget',
  [TabType.Search]: 'search'
}

const tabTranslationKeys: TabMap<string> = {
  [TabType.BackgroundImage]: 'backgroundImageTitle',
  [TabType.CruxNews]: S.CRUX_NEWS_SETTINGS_TITLE,
  [TabType.CruxStats]: 'statsTitle',
  [TabType.Clock]: 'clockTitle',
  [TabType.TopSites]: 'topSitesTitle',
  [TabType.Cards]: 'cards',
  [TabType.Search]: 'searchTitle'
}

const featureFlagSearchWidget = loadTimeData.getBoolean('featureFlagSearchWidget')
export default function Settings(props: Props) {
  const allowedTabTypes = React.useMemo(() => tabTypes.filter(t =>
    (props.allowBackgroundCustomization || t !== TabType.BackgroundImage) &&
    (featureFlagSearchWidget || t !== TabType.Search) &&
    (!props.newTabData.isCruxNewsDisabledByPolicy ||
      t !== TabType.CruxNews)
  ), [
    props.allowBackgroundCustomization,
    props.newTabData.isCruxNewsDisabledByPolicy
  ])
  const [activeTab, setActiveTab] = React.useState(props.allowBackgroundCustomization
    ? TabType.BackgroundImage
    : TabType.CruxStats)
  const { customizePage, setCustomizePage } = useCruxNews()

  const changeTab = React.useCallback((tab: TabType) => {
    if (tab === TabType.CruxNews) {
      setCustomizePage('news')
      return
    }

    setActiveTab(tab)
  }, [])

  // When the outside world tells us to update the active tab, do so.
  React.useEffect(() => {
    if (!props.setActiveTab || !allowedTabTypes.includes(props.setActiveTab)) return
    changeTab(props.setActiveTab)
  }, [props.setActiveTab])

  return <SettingsDialog
    isOpen={props.showSettingsMenu}
    showClose
    onClose={() => { props.onClose?.() }}
    backdropClickCloses={!customizePage}
  >
    <SettingsTitle slot='title'>
      {getLocale('dashboardSettingsTitle')}
    </SettingsTitle>
    <SettingsContent id='settingsBody'>
      <Sidebar id="sidebar">
        <NavigationMenu>
          {allowedTabTypes.map(tabType =>
            <SidebarItem
              key={tabType}
              icon={tabIcons[tabType]}
              isCurrent={activeTab === tabType}
              onClick={() => changeTab(tabType)}
            >
              {getLocale(tabTranslationKeys[tabType])}
            </SidebarItem>)}
        </NavigationMenu>
      </Sidebar>
      <SettingsFeatureBody id='content'>
        {/* Empty loading fallback is ok here since we are loading from local disk. */}
        <React.Suspense fallback={(<div />)}>
          {activeTab === TabType.BackgroundImage && <BackgroundImageSettings
            newTabData={props.newTabData}
            toggleBrandedWallpaperOptIn={props.toggleBrandedWallpaperOptIn}
            toggleShowBackgroundImage={props.toggleShowBackgroundImage}
            chooseNewCustomImageBackground={props.chooseNewCustomImageBackground}
            setCustomImageBackground={props.setCustomImageBackground}
            removeCustomImageBackground={props.removeCustomImageBackground}
            setCruxBackground={props.setCruxBackground}
            setColorBackground={props.setColorBackground}
            brandedWallpaperOptIn={props.brandedWallpaperOptIn}
            showBackgroundImage={props.showBackgroundImage}
            featureCustomBackgroundEnabled={props.featureCustomBackgroundEnabled}
            onEnableRewards={props.onEnableRewards}
            cruxRewardsSupported={props.cruxRewardsSupported}
          />}
          {activeTab === TabType.CruxStats && <CruxStatsSettings />}
          {activeTab === TabType.TopSites && <TopSitesSettings
            toggleShowTopSites={props.toggleShowTopSites}
            showTopSites={props.showTopSites}
            customLinksEnabled={props.customLinksEnabled}
            setMostVisitedSettings={props.setMostVisitedSettings}
          />}
          {activeTab === TabType.Clock && <ClockSettings />}
          {activeTab === TabType.Cards && <CardsSettings
            toggleCards={props.toggleCards}
            cardsHidden={props.cardsHidden}
            toggleShowCruxTalk={props.toggleShowCruxTalk}
            showCruxTalk={props.showCruxTalk}
            cruxTalkSupported={props.cruxTalkSupported}
            toggleShowRewards={props.toggleShowRewards}
            cruxRewardsSupported={props.cruxRewardsSupported}
            showRewards={props.showRewards}
          />}
          {activeTab === TabType.Search && <SearchSettings />}
        </React.Suspense>
      </SettingsFeatureBody>
    </SettingsContent>
  </SettingsDialog>
}

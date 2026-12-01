// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import * as React from 'react'

import {
  FeaturedSettingsWidget,
  StyledBannerImage,
  StyledSettingsInfo,
  StyledSettingsTitle,
  StyledSettingsCopy,
  SettingsWidget,
  StyledWidgetSettings,
  ToggleCardsWrapper,
  ToggleCardsTitle,
  ToggleCardsCopy,
  ToggleCardsSwitch,
  ToggleCardsText
} from '../../../components/default'
import cruxTalkBanner from './assets/crux-talk.png'
import cruxVPNBanner from './assets/crux-vpn.png'
import rewardsBanner from './assets/cruxrewards.png'
import Toggle from '@brave/nala/react/toggle'
import Button from '@brave/nala/react/button'

import { getLocale } from '$web-common/locale'
import { loadTimeData } from '$web-common/loadTimeData'
import Icon from '@brave/nala/react/icon'
import styled, { css } from 'styled-components'
import { spacing } from '@brave/nala/tokens/css/variables'
import { useNewTabPref } from '../../../hooks/usePref'

const StyledButton = styled(Button) <{ float: boolean }>`
  margin-top: ${spacing.xl};
  width: fit-content;
  ${p => p.float && css`
    float: right;
    margin-right: ${spacing.m};
  `}
`

interface Props {
  toggleShowCruxTalk: () => void
  showCruxTalk: boolean
  cruxTalkSupported: boolean
  toggleShowRewards: () => void
  showRewards: boolean
  cruxRewardsSupported: boolean
  toggleCards: (show: boolean) => void
  cardsHidden: boolean
}

const ToggleButton = ({ on, toggleFunc, float }: { on: boolean, toggleFunc: any, float?: boolean }) => {
  return <StyledButton onClick={toggleFunc} kind={on ? 'outline' : 'filled'} float={!!float}>
    <div slot="icon-before">
      <Icon name={on ? 'eye-off' : 'plus-add'} />
    </div>
    {getLocale(on ? 'hideWidget' : 'addWidget')}
  </StyledButton>
}

function CardSettings({ toggleShowCruxTalk, showCruxTalk, cruxTalkSupported, toggleShowRewards, showRewards, cruxRewardsSupported, toggleCards, cardsHidden }: Props) {
  const [showCruxVPN, saveShowCruxVPN] = useNewTabPref('showCruxVPN')
  const [isCruxTalkDisabledByPolicy] = useNewTabPref(
    'isCruxTalkDisabledByPolicy'
  )

  return <StyledWidgetSettings>
    {cruxTalkSupported && !isCruxTalkDisabledByPolicy &&
      <FeaturedSettingsWidget>
      <StyledBannerImage src={cruxTalkBanner} />
      <StyledSettingsInfo>
        <StyledSettingsTitle>
          {getLocale('cruxTalkWidgetTitle')}
        </StyledSettingsTitle>
        <StyledSettingsCopy>
          {getLocale('cruxTalkWidgetWelcomeTitle')}
        </StyledSettingsCopy>
      </StyledSettingsInfo>
      <ToggleButton on={showCruxTalk} toggleFunc={toggleShowCruxTalk} float />
    </FeaturedSettingsWidget>}
    {cruxRewardsSupported && <SettingsWidget>
      <StyledBannerImage src={rewardsBanner} />
      <StyledSettingsInfo>
        <StyledSettingsTitle>
          {getLocale('cruxRewardsTitle')}
        </StyledSettingsTitle>
        <StyledSettingsCopy>
          {getLocale('rewardsWidgetDesc')}
        </StyledSettingsCopy>
      </StyledSettingsInfo>
      <ToggleButton on={showRewards} toggleFunc={toggleShowRewards} />
    </SettingsWidget>}
    {loadTimeData.getBoolean('vpnWidgetSupported') && <SettingsWidget>
      <StyledBannerImage src={cruxVPNBanner} />
      <StyledSettingsInfo>
        <StyledSettingsTitle>
          {getLocale('cruxVpnWidgetSettingTitle')}
        </StyledSettingsTitle>
        <StyledSettingsCopy>
          {getLocale('cruxVpnWidgetSettingDesc')}
        </StyledSettingsCopy>
      </StyledSettingsInfo>
      <ToggleButton on={showCruxVPN!} toggleFunc={() => saveShowCruxVPN(!showCruxVPN)} />
    </SettingsWidget>}
    <FeaturedSettingsWidget>
      <ToggleCardsWrapper>
        <ToggleCardsText>
          <ToggleCardsTitle>
            {getLocale('cardsToggleTitle')}
          </ToggleCardsTitle>
          <ToggleCardsCopy>
            {getLocale('cardsToggleDesc')}
          </ToggleCardsCopy>
        </ToggleCardsText>
        <ToggleCardsSwitch>
          <Toggle
            size='small'
            onChange={() => toggleCards(cardsHidden)}
            checked={!cardsHidden}
          />
        </ToggleCardsSwitch>
      </ToggleCardsWrapper>
    </FeaturedSettingsWidget>
  </StyledWidgetSettings>
}

export default React.memo(CardSettings)

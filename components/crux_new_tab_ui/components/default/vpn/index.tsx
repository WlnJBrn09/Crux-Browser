/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

import * as React from 'react'

import createWidget, { WidgetProps } from '../widget/index'
import { StyledCard, StyledTitleTab } from '../widgetCard'
import { VPNMainWidget, VPNPromoWidget, VPNWidgetTitle } from '../vpn/vpn_card'
import { CruxVPNState } from 'components/crux_new_tab_ui/reducers/crux_vpn'
import * as CruxVPN from '../../../api/cruxVpn'
import { useNewTabPref } from '../../../hooks/usePref'

export interface VPNProps {
  showContent: boolean
  onShowContent: () => void
  cruxVPNState: CruxVPNState
}

const VPNWidgetInternal = createWidget((props: VPNProps) => {
  if (!props.showContent) {
    return (
      <StyledTitleTab onClick={props.onShowContent}>
        <VPNWidgetTitle />
      </StyledTitleTab>
    )
  }

  return (
    <StyledCard>
      {props.cruxVPNState.purchasedState ===
      CruxVPN.PurchasedState.PURCHASED ? (
        <VPNMainWidget
          connectionState={props.cruxVPNState.connectionState}
          selectedRegion={props.cruxVPNState.selectedRegion}
        />
      ) : (
        <VPNPromoWidget />
      )}
    </StyledCard>
  )
})

export const VPNWidget = (props: WidgetProps & VPNProps) => {
  const [, saveShowCruxVPN] = useNewTabPref('showCruxVPN')

  return (
    <VPNWidgetInternal
      {...props}
      hideWidget={() => saveShowCruxVPN(false)}
    />
  )
}

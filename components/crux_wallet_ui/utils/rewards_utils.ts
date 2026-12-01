// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// Assets
import {
  UpholdIcon,
  ZebpayIcon,
  BitflyerIcon,
} from '../assets/svg-icons/provider_icons'

// Utils
import { getLocale } from '../../common/locale'
import Amount from './amount'

// Types
import { CruxWallet, externalWalletProviders } from '../constants/types'
import { ExternalWalletProvider } from '../../crux_rewards/resources/shared/lib/external_wallet'
import { BatRewardsContractAddress } from '../common/constants/registry'

export const getRewardsProviderName = (provider?: string) => {
  if (!provider) {
    return ''
  }

  const localeString = `CRUX_WALLET_${provider.toUpperCase()}`
  try {
    const foundLocale = getLocale(localeString)
    // If getLocale returns the string it was passed, that means
    // no localization string was found. So we return the
    // provider in that case.
    return foundLocale === localeString ? provider : foundLocale
  } catch (error) {
    return provider
  }
}

export const getRewardsAccountName = (provider?: string) => {
  if (!provider) {
    return ''
  }
  return getLocale(S.CRUX_WALLET_REWARDS_ACCOUNT).replace(
    '$1',
    getRewardsProviderName(provider),
  )
}

export const getRewardsTokenDescription = (
  provider: ExternalWalletProvider | null,
) => {
  if (!provider) {
    return ''
  }
  return getLocale(S.CRUX_WALLET_CRUX_REWARDS_DESCRIPTION).replace(
    '$1',
    getRewardsProviderName(provider),
  )
}

export const getNormalizedExternalRewardsWallet = (
  externalRewardsProvider?: ExternalWalletProvider | null,
): CruxWallet.AccountInfo | undefined => {
  if (!externalRewardsProvider) {
    return undefined
  }
  return {
    accountId: {
      address: '0x',
      accountIndex: 0,
      coin: CruxWallet.CoinType.ETH,
      keyringId: 0,
      kind: 0,
      uniqueKey: externalRewardsProvider,
    },
    address: '0x',
    hardware: undefined,
    name: getRewardsAccountName(externalRewardsProvider),
  }
}

export const getNormalizedExternalRewardsNetwork = (
  externalRewardsProvider?: ExternalWalletProvider | null,
): CruxWallet.NetworkInfo | undefined => {
  if (!externalRewardsProvider) {
    return undefined
  }
  return {
    activeRpcEndpointIndex: 0,
    blockExplorerUrls: [''],
    chainId: externalRewardsProvider,
    chainName: getRewardsProviderName(externalRewardsProvider),
    coin: 0,
    supportedKeyrings: [],
    decimals: 0,
    iconUrls: [],
    rpcEndpoints: [],
    symbol: externalRewardsProvider,
    symbolName: externalRewardsProvider,
  }
}

export const getIsRewardsAccount = (
  accountId?: Pick<CruxWallet.AccountId, 'uniqueKey'>,
) => {
  if (!accountId) {
    return false
  }
  return externalWalletProviders.includes(accountId.uniqueKey)
}

export const getIsRewardsNetwork = (
  network?: Pick<CruxWallet.NetworkInfo, 'chainId'>,
) => {
  if (!network) {
    return false
  }
  return externalWalletProviders.includes(network.chainId)
}

export const getIsRewardsToken = (
  token?: Pick<CruxWallet.BlockchainToken, 'chainId'>,
) => {
  if (!token) {
    return false
  }
  return externalWalletProviders.includes(token.chainId)
}

export const getRewardsProviderIcon = (
  provider: ExternalWalletProvider | null,
) => {
  switch (provider) {
    case 'bitflyer':
      return BitflyerIcon
    case 'uphold':
      return UpholdIcon
    case 'zebpay':
      return ZebpayIcon
    default:
      return ''
  }
}

export const getRewardsProviderBackground = (
  provider: ExternalWalletProvider | null,
) => {
  switch (provider) {
    case 'bitflyer':
      return 'rgb(52, 152, 212)'
    case 'uphold':
      return 'rgb(73, 204, 104)'
    case 'zebpay':
      return 'rgb(3, 116, 242)'
    default:
      return ''
  }
}

export const getRewardsBATToken = (
  provider: ExternalWalletProvider | undefined,
): CruxWallet.BlockchainToken | undefined => {
  if (!provider) {
    return undefined
  }
  return {
    contractAddress: BatRewardsContractAddress,
    name: 'Basic Attention Token',
    symbol: 'BAT',
    logo: 'bat.png',
    isCompressed: false,
    isErc20: true,
    isErc721: false,
    isErc1155: false,
    splTokenProgram: CruxWallet.SPLTokenProgram.kUnsupported,
    isNft: false,
    isSpam: false,
    decimals: 18,
    visible: true,
    tokenId: '',
    coingeckoId: '',
    coin: CruxWallet.CoinType.ETH,
    zcashTokenType: CruxWallet.ZCashTokenType.kNone,
    chainId: provider,
  }
}

/** Style guide: BAT balances use three decimal places (`80.000 BAT`). */
export const formatBATBalance = (balance?: number) => {
  const formatted = new Amount(balance ?? 0).formatFixed(3)
  return formatted === '' ? '0.000 BAT' : `${formatted} BAT`
}

export const isRewardsAssetId = (assetId: string) => {
  const assetIdLower = assetId.toLowerCase()

  return (
    assetIdLower.includes(BatRewardsContractAddress.toLowerCase())
    && externalWalletProviders.some((provider) =>
      assetIdLower.includes(provider),
    )
  )
}

// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { assertNotReached } from 'chrome://resources/js/assert.js'

// types
import { CruxWallet, SerializableSolanaTxData } from '../constants/types'

export const emptyNetwork: CruxWallet.NetworkInfo = {
  chainId: '',
  chainName: '',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [],
  blockExplorerUrls: [],
  iconUrls: [],
  symbol: '',
  symbolName: '',
  decimals: 0,
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [],
}

export const getNetworkInfo = (
  chainId: string,
  coin: CruxWallet.CoinType,
  list: CruxWallet.NetworkInfo[],
) => {
  for (let it of list) {
    if (it.chainId === chainId && it.coin === coin) {
      return it
    }
  }
  return emptyNetwork
}

export const networkSupportsAccount = (
  network: Pick<CruxWallet.NetworkInfo, 'coin' | 'supportedKeyrings'>,
  accountId: CruxWallet.AccountId,
) => {
  return (
    network.coin === accountId.coin
    && network.supportedKeyrings.includes(accountId.keyringId)
  )
}

export const filterNetworksForAccount = (
  networks: CruxWallet.NetworkInfo[],
  accountId: CruxWallet.AccountId,
): CruxWallet.NetworkInfo[] => {
  if (!networks) {
    return []
  }
  return networks.filter((network) =>
    networkSupportsAccount(network, accountId),
  )
}

export const getTokensNetwork = (
  networks: CruxWallet.NetworkInfo[],
  token: CruxWallet.BlockchainToken,
): CruxWallet.NetworkInfo => {
  if (!networks) {
    return emptyNetwork
  }

  const network = networks.filter((n) => n.chainId === token.chainId)
  if (network.length > 1) {
    return (
      network?.find(
        (n) => n.symbol.toLowerCase() === token.symbol.toLowerCase(),
      ) ?? emptyNetwork
    )
  }

  return network[0] ?? emptyNetwork
}

export type TxDataPresence = {
  ethTxData?: Partial<CruxWallet.TxDataUnion['ethTxData']> | undefined
  ethTxData1559?: Partial<CruxWallet.TxDataUnion['ethTxData1559']> | undefined
  solanaTxData?:
    | Partial<CruxWallet.TxDataUnion['solanaTxData']>
    | SerializableSolanaTxData
    | undefined
  filTxData?: Partial<CruxWallet.TxDataUnion['filTxData']> | undefined
  btcTxData?: Partial<CruxWallet.TxDataUnion['btcTxData']> | undefined
  zecTxData?: Partial<CruxWallet.TxDataUnion['zecTxData']> | undefined
  cardanoTxData?: Partial<CruxWallet.TxDataUnion['cardanoTxData']> | undefined
  polkadotTxData?:
    | Partial<CruxWallet.TxDataUnion['polkadotTxData']>
    | undefined
}

export const getCoinFromTxDataUnion = <T extends TxDataPresence>(
  txDataUnion: T,
): CruxWallet.CoinType => {
  if (txDataUnion.ethTxData || txDataUnion.ethTxData1559) {
    return CruxWallet.CoinType.ETH
  }
  if (txDataUnion.filTxData) {
    return CruxWallet.CoinType.FIL
  }
  if (txDataUnion.solanaTxData) {
    return CruxWallet.CoinType.SOL
  }
  if (txDataUnion.btcTxData) {
    return CruxWallet.CoinType.BTC
  }
  if (txDataUnion.zecTxData) {
    return CruxWallet.CoinType.ZEC
  }
  if (txDataUnion.cardanoTxData) {
    return CruxWallet.CoinType.ADA
  }
  if (txDataUnion.polkadotTxData) {
    return CruxWallet.CoinType.DOT
  }

  assertNotReached('Unknown transaction coin')
}

export const reduceNetworkDisplayName = (name?: string) => {
  if (!name) {
    return ''
  }
  return name.split(' ')[0]
}

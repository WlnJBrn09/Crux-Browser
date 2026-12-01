// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxWallet, CreateAccountOptionsType } from '../constants/types'
import { getLocale } from '../../common/locale'
import { getCreateAccountLogo } from './asset-options'

export const CreateAccountOptions = (options: {
  visibleNetworks: CruxWallet.NetworkInfo[]
  isFilecoinEnabled: boolean
  isBitcoinEnabled: boolean
  isZCashEnabled: boolean
  isCardanoEnabled: boolean
  isPolkadotEnabled: boolean
}): CreateAccountOptionsType[] => {
  const isNetworkVisible = (coin: CruxWallet.CoinType, chaiId: string) => {
    return !!options.visibleNetworks.find(
      (n) => n.coin === coin && n.chainId === chaiId,
    )
  }

  const accounts: CreateAccountOptionsType[] = []
  const testnetAccounts: CreateAccountOptionsType[] = []

  accounts.push({
    description: getLocale(S.CRUX_WALLET_CREATE_ACCOUNT_ETHEREUM_DESCRIPTION),
    name: 'Ethereum',
    coin: CruxWallet.CoinType.ETH,
    icon: getCreateAccountLogo(CruxWallet.CoinType.ETH),
    chainIcons: ['eth-color', 'matic-color', 'op-color', 'aurora-color'],
  })

  accounts.push({
    description: getLocale(S.CRUX_WALLET_CREATE_ACCOUNT_SOLANA_DESCRIPTION),
    name: 'Solana',
    coin: CruxWallet.CoinType.SOL,
    icon: getCreateAccountLogo(CruxWallet.CoinType.SOL),
    chainIcons: ['sol-color'],
  })

  if (options.isFilecoinEnabled) {
    accounts.push({
      description: getLocale(
        S.CRUX_WALLET_CREATE_ACCOUNT_FILECOIN_DESCRIPTION,
      ),
      name: 'Filecoin',
      coin: CruxWallet.CoinType.FIL,
      fixedNetwork: CruxWallet.FILECOIN_MAINNET,
      icon: getCreateAccountLogo(CruxWallet.CoinType.FIL),
      chainIcons: ['filecoin-color'],
    })
    if (
      isNetworkVisible(CruxWallet.CoinType.FIL, CruxWallet.FILECOIN_TESTNET)
    ) {
      testnetAccounts.push({
        description: getLocale(
          S.CRUX_WALLET_CREATE_ACCOUNT_FILECOIN_TESTNET_DESCRIPTION,
        ),
        name: 'Filecoin Testnet',
        coin: CruxWallet.CoinType.FIL,
        fixedNetwork: CruxWallet.FILECOIN_TESTNET,
        icon: getCreateAccountLogo(CruxWallet.CoinType.FIL),
        chainIcons: ['filecoin-color'],
      })
    }
  }

  if (options.isBitcoinEnabled) {
    accounts.push({
      description: getLocale(S.CRUX_WALLET_CREATE_ACCOUNT_BITCOIN_DESCRIPTION),
      name: 'Bitcoin',
      fixedNetwork: CruxWallet.BITCOIN_MAINNET,
      coin: CruxWallet.CoinType.BTC,
      icon: getCreateAccountLogo(CruxWallet.CoinType.BTC),
      chainIcons: ['btc-color'],
    })
    if (
      isNetworkVisible(CruxWallet.CoinType.BTC, CruxWallet.BITCOIN_TESTNET)
    ) {
      testnetAccounts.push({
        description: getLocale(
          S.CRUX_WALLET_CREATE_ACCOUNT_BITCOIN_TESTNET_DESCRIPTION,
        ),
        name: 'Bitcoin Testnet',
        fixedNetwork: CruxWallet.BITCOIN_TESTNET,
        coin: CruxWallet.CoinType.BTC,
        icon: getCreateAccountLogo(CruxWallet.CoinType.BTC),
        chainIcons: ['btc-color'],
      })
    }
  }

  if (options.isZCashEnabled) {
    accounts.push({
      description: getLocale(S.CRUX_WALLET_CREATE_ACCOUNT_ZCASH_DESCRIPTION),
      name: 'Zcash',
      fixedNetwork: CruxWallet.Z_CASH_MAINNET,
      coin: CruxWallet.CoinType.ZEC,
      icon: getCreateAccountLogo(CruxWallet.CoinType.ZEC),
      chainIcons: [],
    })
    if (
      isNetworkVisible(CruxWallet.CoinType.ZEC, CruxWallet.Z_CASH_TESTNET)
    ) {
      testnetAccounts.push({
        description: getLocale(
          S.CRUX_WALLET_CREATE_ACCOUNT_ZCASH_TESTNET_DESCRIPTION,
        ),
        name: 'Zcash Testnet',
        fixedNetwork: CruxWallet.Z_CASH_TESTNET,
        coin: CruxWallet.CoinType.ZEC,
        icon: getCreateAccountLogo(CruxWallet.CoinType.ZEC),
        chainIcons: [],
      })
    }
  }

  if (options.isCardanoEnabled) {
    accounts.push({
      description: getLocale(S.CRUX_WALLET_CREATE_ACCOUNT_CARDANO_DESCRIPTION),
      name: 'Cardano',
      fixedNetwork: CruxWallet.CARDANO_MAINNET,
      coin: CruxWallet.CoinType.ADA,
      icon: getCreateAccountLogo(CruxWallet.CoinType.ADA),
      chainIcons: ['ada-color'],
    })
    if (
      isNetworkVisible(CruxWallet.CoinType.ADA, CruxWallet.CARDANO_TESTNET)
    ) {
      testnetAccounts.push({
        description: getLocale(
          S.CRUX_WALLET_CREATE_ACCOUNT_CARDANO_TESTNET_DESCRIPTION,
        ),
        name: 'Cardano Testnet',
        fixedNetwork: CruxWallet.CARDANO_TESTNET,
        coin: CruxWallet.CoinType.ADA,
        icon: getCreateAccountLogo(CruxWallet.CoinType.ADA),
        chainIcons: ['ada-color'],
      })
    }
  }

  if (options.isPolkadotEnabled) {
    accounts.push({
      description: getLocale(
        S.CRUX_WALLET_CREATE_ACCOUNT_POLKADOT_DESCRIPTION,
      ),
      name: 'Polkadot',
      coin: CruxWallet.CoinType.DOT,
      fixedNetwork: CruxWallet.POLKADOT_MAINNET,
      icon: getCreateAccountLogo(CruxWallet.CoinType.DOT),
      chainIcons: ['dot-color'],
    })

    if (
      isNetworkVisible(CruxWallet.CoinType.DOT, CruxWallet.POLKADOT_TESTNET)
    ) {
      testnetAccounts.push({
        description: getLocale(
          S.CRUX_WALLET_CREATE_ACCOUNT_POLKADOT_TESTNET_DESCRIPTION,
        ),
        name: 'Polkadot Westend',
        fixedNetwork: CruxWallet.POLKADOT_TESTNET,
        coin: CruxWallet.CoinType.DOT,
        icon: getCreateAccountLogo(CruxWallet.CoinType.DOT),
        chainIcons: ['dot-color'],
      })
    }
  }

  return accounts.concat(testnetAccounts)
}

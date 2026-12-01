// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { NativeAssetBalanceRegistry } from '../common/constants/mocks'
import { TokenBalancesRegistry } from '../common/slices/entities/token-balance.entity'
import { CruxWallet, RewardsExternalWallet } from './types'

export interface WalletApiDataOverrides {
  isWalletCreated?: boolean
  selectedCoin?: CruxWallet.CoinType
  selectedAccountId?: CruxWallet.AccountId
  chainIdsForCoins?: Record<CruxWallet.CoinType, string>
  networks?: CruxWallet.NetworkInfo[]
  defaultBaseCurrency?: string
  transactionInfos?: CruxWallet.TransactionInfo[]
  blockchainTokens?: CruxWallet.BlockchainToken[]
  userAssets?: CruxWallet.BlockchainToken[]
  accountInfos?: CruxWallet.AccountInfo[]
  nativeBalanceRegistry?: NativeAssetBalanceRegistry
  tokenBalanceRegistry?: TokenBalancesRegistry
  signSolTransactionsRequests?: CruxWallet.SignSolTransactionsRequest[]
  signCardanoTransactionRequests?: CruxWallet.SignCardanoTransactionRequest[]
  signMessageRequests?: CruxWallet.SignMessageRequest[]
}

export type CruxRewardsProxyOverrides = Partial<{
  rewardsEnabled: boolean
  balance: number
  externalWallet: RewardsExternalWallet | null
  isRewardsCardVerified: boolean
}>

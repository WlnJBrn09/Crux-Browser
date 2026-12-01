// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { assertNotReached } from 'chrome://resources/js/assert.js'
import { getLocale } from '$web-common/locale'

// types
import {
  CruxWallet,
  BitcoinMainnetKeyringIds,
  BitcoinTestnetKeyringIds,
  ZCashTestnetKeyringIds,
  CardanoTestnetKeyringIds,
  PolkadotMainnetKeyringIds,
  PolkadotTestnetKeyringIds,
  SupportedTestNetworks,
} from '../constants/types'

// constants
import registry from '../common/constants/registry'

// utils
import { reduceAddress } from './reduce-address'
import { EntityState } from '@reduxjs/toolkit'

export const sortAccountsByName = (accounts: CruxWallet.AccountInfo[]) => {
  return [...accounts].sort(function (
    a: CruxWallet.AccountInfo,
    b: CruxWallet.AccountInfo,
  ) {
    if (a.name < b.name) {
      return -1
    }

    if (a.name > b.name) {
      return 1
    }

    return 0
  })
}

export const groupAccountsById = (
  accounts: CruxWallet.AccountInfo[],
  key: string,
) => {
  return accounts.reduce<Record<string, CruxWallet.AccountInfo[]>>(
    (result, obj) => {
      const resultKey: any = obj[key as keyof CruxWallet.AccountInfo]
      ;(result[resultKey] = result[resultKey] || []).push(obj)
      return result
    },
    {},
  )
}

export const findAccountByUniqueKey = <
  T extends { accountId: { uniqueKey: string } },
>(
  accounts: T[],
  uniqueKey: string | undefined,
): T | undefined => {
  if (!uniqueKey) {
    return
  }

  return accounts.find((account) => uniqueKey === account.accountId.uniqueKey)
}

export const entityIdFromAccountId = (
  accountId: Pick<CruxWallet.AccountId, 'uniqueKey'>,
) => {
  return accountId.uniqueKey
}

export const findAccountByAddress = (
  address: string,
  accounts: EntityState<CruxWallet.AccountInfo> | undefined,
): CruxWallet.AccountInfo | undefined => {
  if (!address || !accounts) return undefined
  for (const id of accounts.ids) {
    if (
      accounts.entities[id]?.address.toLowerCase() === address.toLowerCase()
    ) {
      return accounts.entities[id]
    }
  }
  return undefined
}

// Polkadot parachains may encode an account's address with a different ss58
// prefix than the keyring default stored in `account.address`. Given a map of
// each account's chain-correct address (keyed by uniqueKey, see
// `getPolkadotAddressesForNetwork`), match a recipient by its re-encoded
// address so own-account recipients are recognized regardless of prefix.
export const findAccountByPolkadotAddress = (
  address: string,
  accounts: EntityState<CruxWallet.AccountInfo> | undefined,
  polkadotAddressesByUniqueKey: Record<string, string>,
): CruxWallet.AccountInfo | undefined => {
  if (!address || !accounts) return undefined
  const lowerAddress = address.toLowerCase()
  for (const id of accounts.ids) {
    const account = accounts.entities[id]
    const chainAddress =
      account && polkadotAddressesByUniqueKey[account.accountId.uniqueKey]
    if (chainAddress && chainAddress.toLowerCase() === lowerAddress) {
      return account
    }
  }
  return undefined
}

export const findAccountByAccountId = (
  accountId: Pick<CruxWallet.AccountId, 'uniqueKey'>,
  accounts: EntityState<CruxWallet.AccountInfo> | undefined,
): CruxWallet.AccountInfo | undefined => {
  if (!accounts) {
    return undefined
  }

  return accounts.entities[entityIdFromAccountId(accountId)]
}

export const getAddressLabel = (
  address: string,
  accounts?: EntityState<CruxWallet.AccountInfo>,
  // When provided, recipients are matched against accounts' chain-correct
  // Polkadot addresses (see `findAccountByPolkadotAddress`) before falling back
  // to the keyring-default address comparison.
  polkadotAddressesByUniqueKey?: Record<string, string>,
): string => {
  if (!accounts) {
    return (
      registry[address.toLowerCase() as keyof typeof registry]
      ?? reduceAddress(address)
    )
  }
  return (
    registry[address.toLowerCase() as keyof typeof registry]
    ?? (polkadotAddressesByUniqueKey
      ? findAccountByPolkadotAddress(
          address,
          accounts,
          polkadotAddressesByUniqueKey,
        )?.name
      : undefined)
    ?? findAccountByAddress(address, accounts)?.name
    ?? reduceAddress(address)
  )
}

export const getAccountLabel = (
  accountId: CruxWallet.AccountId,
  accounts: EntityState<CruxWallet.AccountInfo>,
): string => {
  return (
    findAccountByAccountId(accountId, accounts)?.name
    ?? reduceAddress(accountId.address)
  )
}

export function isHardwareAccount(account: CruxWallet.AccountId) {
  return account.kind === CruxWallet.AccountKind.kHardware
}

export const usesUniqueKeyPermissions = (coin: CruxWallet.CoinType) => {
  return coin === CruxWallet.CoinType.ADA || coin === CruxWallet.CoinType.DOT
}

export const isPolkadotRelayNetwork = (chainId: string) => {
  return (
    chainId === CruxWallet.POLKADOT_MAINNET
    || chainId === CruxWallet.POLKADOT_TESTNET
  )
}

export const keyringIdForNewAccount = (
  coin: CruxWallet.CoinType,
  chainId?: string | undefined,
) => {
  if (coin === CruxWallet.CoinType.ETH) {
    return CruxWallet.KeyringId.kDefault
  }

  if (coin === CruxWallet.CoinType.SOL) {
    return CruxWallet.KeyringId.kSolana
  }

  if (coin === CruxWallet.CoinType.FIL) {
    if (chainId === CruxWallet.FILECOIN_MAINNET) {
      return CruxWallet.KeyringId.kFilecoin
    }
    if (chainId === CruxWallet.FILECOIN_TESTNET) {
      return CruxWallet.KeyringId.kFilecoinTestnet
    }
  }

  if (coin === CruxWallet.CoinType.BTC) {
    if (chainId === CruxWallet.BITCOIN_MAINNET) {
      return CruxWallet.KeyringId.kBitcoin84
    }
    if (chainId === CruxWallet.BITCOIN_TESTNET) {
      return CruxWallet.KeyringId.kBitcoin84Testnet
    }
  }

  if (coin === CruxWallet.CoinType.ZEC) {
    if (chainId === CruxWallet.Z_CASH_MAINNET) {
      return CruxWallet.KeyringId.kZCashMainnet
    }
    if (chainId === CruxWallet.Z_CASH_TESTNET) {
      return CruxWallet.KeyringId.kZCashTestnet
    }
  }

  if (coin === CruxWallet.CoinType.ADA) {
    if (chainId === CruxWallet.CARDANO_MAINNET) {
      return CruxWallet.KeyringId.kCardanoMainnet
    }
    if (chainId === CruxWallet.CARDANO_TESTNET) {
      return CruxWallet.KeyringId.kCardanoTestnet
    }
  }

  if (coin === CruxWallet.CoinType.DOT && chainId) {
    if (
      [
        CruxWallet.POLKADOT_MAINNET,
        CruxWallet.POLKADOT_MAINNET_ASSET_HUB,
      ].includes(chainId)
    ) {
      return CruxWallet.KeyringId.kPolkadotMainnet
    }
    if (
      [
        CruxWallet.POLKADOT_TESTNET,
        CruxWallet.POLKADOT_TESTNET_ASSET_HUB,
        CruxWallet.POLKADOT_PASEO_ASSET_HUB,
      ].includes(chainId)
    ) {
      return CruxWallet.KeyringId.kPolkadotTestnet
    }
  }

  assertNotReached(`Unknown coin ${coin} and chainId ${chainId}`)
}

export const getAccountTypeDescription = (accountId: CruxWallet.AccountId) => {
  switch (accountId.coin) {
    case CruxWallet.CoinType.ETH:
      return getLocale(S.CRUX_WALLET_ETH_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.SOL:
      return getLocale(S.CRUX_WALLET_SOL_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.FIL:
      return getLocale(S.CRUX_WALLET_FIL_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.BTC:
      if (BitcoinTestnetKeyringIds.includes(accountId.keyringId)) {
        return getLocale(S.CRUX_WALLET_BTC_TESTNET_ACCOUNT_DESCRIPTION)
      }
      return getLocale(S.CRUX_WALLET_BTC_MAINNET_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.ZEC:
      if (ZCashTestnetKeyringIds.includes(accountId.keyringId)) {
        return getLocale(S.CRUX_WALLET_ZEC_TESTNET_ACCOUNT_DESCRIPTION)
      }
      return getLocale(S.CRUX_WALLET_ZEC_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.ADA:
      if (CardanoTestnetKeyringIds.includes(accountId.keyringId)) {
        return getLocale(S.CRUX_WALLET_CARDANO_TESTNET_ACCOUNT_DESCRIPTION)
      }
      return getLocale(S.CRUX_WALLET_CARDANO_ACCOUNT_DESCRIPTION)
    case CruxWallet.CoinType.DOT:
      if (PolkadotTestnetKeyringIds.includes(accountId.keyringId)) {
        return getLocale(S.CRUX_WALLET_POLKADOT_TESTNET_ACCOUNT_DESCRIPTION)
      }
      return getLocale(S.CRUX_WALLET_POLKADOT_MAINNET_ACCOUNT_DESCRIPTION)
    default:
      assertNotReached(`Unknown coin ${accountId.coin}`)
  }
}

export const isFVMAccount = (
  account: CruxWallet.AccountInfo,
  network: CruxWallet.NetworkInfo,
) => {
  return (
    (network.chainId === CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID
      && account.accountId.keyringId === CruxWallet.KeyringId.kFilecoin)
    || (network.chainId === CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID
      && account.accountId.keyringId === CruxWallet.KeyringId.kFilecoinTestnet)
  )
}

export const getAccountsForNetwork = (
  network: Pick<CruxWallet.NetworkInfo, 'chainId' | 'coin'>,
  accounts: CruxWallet.AccountInfo[],
) => {
  if (network.chainId === CruxWallet.BITCOIN_MAINNET) {
    return accounts.filter((account) =>
      BitcoinMainnetKeyringIds.includes(account.accountId.keyringId),
    )
  }
  if (network.chainId === CruxWallet.BITCOIN_TESTNET) {
    return accounts.filter((account) =>
      BitcoinTestnetKeyringIds.includes(account.accountId.keyringId),
    )
  }
  if (network.chainId === CruxWallet.Z_CASH_MAINNET) {
    return accounts.filter(
      (account) =>
        account.accountId.keyringId === CruxWallet.KeyringId.kZCashMainnet,
    )
  }
  if (network.chainId === CruxWallet.Z_CASH_TESTNET) {
    return accounts.filter(
      (account) =>
        account.accountId.keyringId === CruxWallet.KeyringId.kZCashTestnet,
    )
  }
  if (network.chainId === CruxWallet.FILECOIN_MAINNET) {
    return accounts.filter(
      (account) =>
        account.accountId.keyringId === CruxWallet.KeyringId.kFilecoin,
    )
  }
  if (network.chainId === CruxWallet.FILECOIN_TESTNET) {
    return accounts.filter(
      (account) =>
        account.accountId.keyringId === CruxWallet.KeyringId.kFilecoinTestnet,
    )
  }
  // Polkadot accounts are portable across every parachain and the relay chain,
  // so an account belongs to a network purely by its keyring (mainnet vs
  // testnet) rather than by chainId.
  if (network.coin === CruxWallet.CoinType.DOT) {
    const polkadotKeyringIds = SupportedTestNetworks.includes(network.chainId)
      ? PolkadotTestnetKeyringIds
      : PolkadotMainnetKeyringIds
    return accounts.filter((account) =>
      polkadotKeyringIds.includes(account.accountId.keyringId),
    )
  }
  return accounts.filter((account) => account.accountId.coin === network.coin)
}

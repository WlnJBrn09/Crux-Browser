// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// types
import { BlockExplorerUrlTypes, CruxWallet } from '../constants/types'

// utils
import { getLocale } from '../../common/locale'
import Amount from './amount'

// Proxy
import getWalletPageApiProxy from '../page/wallet_page_api_proxy'

export const buildExplorerUrl = (
  network: Pick<CruxWallet.NetworkInfo, 'chainId' | 'blockExplorerUrls'>,
  type: BlockExplorerUrlTypes,
  value?: string,
  id?: string,
) => {
  const explorerURL = network.blockExplorerUrls[0]

  const fallbackURL = `${explorerURL}/${value}`

  if (type === 'lifi') {
    return `https://scan.li.fi/tx/${value}`
  }

  if (type === 'nft') {
    return id
      ? `${explorerURL}/token/${value}?a=${new Amount(id).format()}`
      : fallbackURL
  }

  if (type === 'contract') {
    return `${explorerURL}/address/${value}/#code`
  }

  const isFileCoinNet =
    network.chainId === CruxWallet.FILECOIN_TESTNET
    || network.chainId === CruxWallet.FILECOIN_MAINNET

  const isFileCoinEvmNet =
    network.chainId === CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID
    || network.chainId === CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID

  const isSolanaMainNet = network.chainId === CruxWallet.SOLANA_MAINNET

  const isSolanaDevOrTestNet =
    network.chainId === CruxWallet.SOLANA_TESTNET
    || network.chainId === CruxWallet.SOLANA_DEVNET

  const isZecNet =
    network.chainId === CruxWallet.Z_CASH_MAINNET
    || network.chainId === CruxWallet.Z_CASH_TESTNET

  const isCardanoNet =
    network.chainId === CruxWallet.CARDANO_MAINNET
    || network.chainId === CruxWallet.CARDANO_TESTNET

  const isPolkadotNet =
    network.chainId === CruxWallet.POLKADOT_MAINNET
    || network.chainId === CruxWallet.POLKADOT_MAINNET_ASSET_HUB
    || network.chainId === CruxWallet.POLKADOT_TESTNET
    || network.chainId === CruxWallet.POLKADOT_TESTNET_ASSET_HUB
    || network.chainId === CruxWallet.POLKADOT_PASEO_ASSET_HUB

  if (isFileCoinNet) {
    return `${explorerURL}?cid=${value}`
  }

  if (isFileCoinEvmNet) {
    return `${explorerURL}/${value}`
  }

  if (isZecNet) {
    if (type === 'address') {
      const lastSlash = explorerURL.lastIndexOf('/')
      return `${explorerURL.substring(0, lastSlash)}/address/${value}`
    }
    return `${explorerURL}/${value}`
  }

  if (isCardanoNet) {
    return `${explorerURL}/${type}/${value}`
  }

  if (isPolkadotNet) {
    // Subscan uses /account/<ss58> for addresses and /extrinsic/<hash> for
    // transactions, rather than the /address/ and /tx/ paths used elsewhere.
    if (type === 'address') {
      return `${explorerURL}/account/${value}`
    }
    if (type === 'tx') {
      return `${explorerURL}/extrinsic/${value}`
    }
    return `${explorerURL}/${value}`
  }

  if (isSolanaMainNet && type === 'token') {
    return `${explorerURL}/address/${value}`
  }

  if (isSolanaDevOrTestNet) {
    const explorerIndex = explorerURL.lastIndexOf('?')
    return `${explorerURL.substring(
      0,
      explorerIndex,
    )}/${type}/${value}${explorerURL.substring(explorerIndex)}`
  }

  if (network.chainId === CruxWallet.BITCOIN_MAINNET) {
    if (type === 'tx') {
      return `${explorerURL}/transactions/btc/${value}`
    }
    if (type === 'address') {
      return `${explorerURL}/addresses/btc/${value}`
    }
    return `${explorerURL}/search?search=${value}`
  }

  return `${explorerURL}/${type}/${value}`
}

export const openBlockExplorerURL = ({
  id,
  network,
  type,
  value,
}: {
  id?: string | undefined
  network?: Pick<
    CruxWallet.NetworkInfo,
    'chainId' | 'blockExplorerUrls'
  > | null
  type: BlockExplorerUrlTypes
  value?: string | undefined
}): (() => void) => {
  return () => {
    if (!network) {
      return
    }

    const explorerBaseURL = network.blockExplorerUrls[0]
    if (!explorerBaseURL || !value) {
      alert(getLocale(S.CRUX_WALLET_TRANSACTION_EXPLORER_MISSING))
      return
    }

    const url = buildExplorerUrl(network, type, value, id)

    if (!chrome.tabs) {
      getWalletPageApiProxy().pageHandler.openTab({ url })
    } else {
      chrome.tabs.create({ url: url }, () => {
        if (chrome.runtime.lastError) {
          console.error(
            'tabs.create failed: ' + chrome.runtime.lastError.message,
          )
        }
      })
    }
  }
}

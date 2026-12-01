/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// Types
import {
  AssetIdsByCollectionNameRegistry,
  CruxWallet,
  SupportedBridgeCoinTypes,
  SupportedSwapCoinTypes,
} from '../constants/types'
import {
  TokenBalancesRegistry, //
} from '../common/slices/entities/token-balance.entity'

// utils
import Amount from './amount'
import { getNetworkLogo, makeNativeAssetLogo } from '../options/asset-options'
import { LOCAL_STORAGE_KEYS } from '../common/constants/local-storage-keys'
import { getBalance } from './balance-utils'

// `pallet_assets` keys assets by a `u32` id, which we store as its decimal
// string representation in `contractAddress`.
const kMaxPolkadotAssetId = 4294967295
const kPolkadotAssetIdRegexp = /^(0|[1-9]\d*)$/

export const isValidPolkadotAssetId = (assetId: string) => {
  return (
    kPolkadotAssetIdRegexp.test(assetId)
    && Number(assetId) <= kMaxPolkadotAssetId
  )
}

export const isSelectedAssetInAssetOptions = (
  selectedAsset: CruxWallet.BlockchainToken,
  assetOptions: CruxWallet.BlockchainToken[],
) => {
  return (
    assetOptions.findIndex((asset) => {
      return (
        asset.contractAddress.toLowerCase()
          === selectedAsset?.contractAddress.toLowerCase()
        && asset.chainId === selectedAsset.chainId
        && asset.symbol.toLowerCase() === selectedAsset.symbol.toLowerCase()
      )
    }) !== -1
  )
}

export const addChainIdToToken = (
  token: CruxWallet.BlockchainToken,
  chainId: string,
) => {
  try {
    token.chainId = chainId
    return token
  } catch {
    // the token object was immutable, return a new token object
    return {
      ...token,
      chainId: chainId,
    }
  }
}

export const addLogoToToken = (
  token: CruxWallet.BlockchainToken,
  logo: string,
) => {
  try {
    token.logo = logo
    return token
  } catch {
    // the token object was immutable, return a new token object
    return {
      ...token,
      logo: logo,
    }
  }
}

export const batSymbols = ['bat', 'wbat', 'bat.e'] as const
export type BatSymbols = (typeof batSymbols)[number]

export const isBat = ({
  symbol,
}: Pick<CruxWallet.BlockchainToken, 'symbol'>) => {
  return batSymbols.includes(symbol.toLowerCase() as BatSymbols)
}

/**
 * alphabetically sorts tokens in this order:
 *  1. Gas
 *  2. BAT
 *  3. non-gas, non-BAT
 */
export const sortNativeAndAndBatAssetsToTop = (
  tokenList: CruxWallet.BlockchainToken[],
) => {
  return [...tokenList].sort((a, b) => {
    // check if Gas/Fee token
    const nativeSort = Number(isNativeAsset(b)) - Number(isNativeAsset(a))
    if (nativeSort !== 0) {
      return nativeSort
    }

    // check if BAT
    const batSort = Number(isBat(b)) - Number(isBat(a))
    if (batSort !== 0) {
      return batSort
    }

    // sort alphabetically
    return a.name.localeCompare(b.name)
  })
}

export const isShieldedToken = (
  token: Pick<CruxWallet.BlockchainToken, 'zcashTokenType'>,
) =>
  token.zcashTokenType === CruxWallet.ZCashTokenType.kOrchard
  || token.zcashTokenType === CruxWallet.ZCashTokenType.kIronwood

// Orchard (NU5) shielded ZEC is being migrated to Ironwood (NU6.3).
export const isLegacyShieldedToken = (
  token: Pick<CruxWallet.BlockchainToken, 'zcashTokenType'>,
) => token.zcashTokenType === CruxWallet.ZCashTokenType.kOrchard

export type GetBlockchainTokenIdArg = Pick<
  CruxWallet.BlockchainToken,
  | 'coin'
  | 'chainId'
  | 'contractAddress'
  | 'isErc721'
  | 'tokenId'
  | 'isNft'
  | 'zcashTokenType'
>

/**
 * @param asset The token to get an id for
 * @returns an id that can be used as a react element key
 */
export const getAssetIdKey = (
  asset: Pick<
    GetBlockchainTokenIdArg,
    'contractAddress' | 'chainId' | 'tokenId' | 'coin' | 'zcashTokenType'
  >,
) => {
  return asset.tokenId
    ? `${asset.coin}-${asset.contractAddress.toLowerCase()}-${asset.tokenId}-${
        asset.chainId
      }`
    : asset.zcashTokenType === CruxWallet.ZCashTokenType.kIronwood
      ? `${asset.coin}-${asset.contractAddress.toLowerCase()}-${asset.chainId}-ironwood`
      : asset.zcashTokenType === CruxWallet.ZCashTokenType.kOrchard
        ? `${asset.coin}-${asset.contractAddress.toLowerCase()}-${asset.chainId}-shielded`
        : `${asset.coin}-${asset.contractAddress.toLowerCase()}-${asset.chainId}`
}

export const dedupeAssetsByIdKey = (assets: CruxWallet.BlockchainToken[]) => {
  const seenIds = new Set<string>()
  return assets.filter((asset) => {
    const id = getAssetIdKey(asset)
    if (seenIds.has(id)) {
      return false
    }
    seenIds.add(id)
    return true
  })
}

export const findTokenByContractAddress = <
  T extends Pick<CruxWallet.BlockchainToken, 'contractAddress'>,
>(
  contractAddress: string,
  tokensList: T[],
): T | undefined => {
  return tokensList.find(
    (token) =>
      token.contractAddress.toLowerCase() === contractAddress.toLowerCase(),
  )
}

// Address-only matching can bind a watched asset from another chain, which
// carries that chain's decimals and network into a signature preview.
export const findTokenByChainAndContractAddress = <
  T extends Pick<
    CruxWallet.BlockchainToken,
    'contractAddress' | 'chainId' | 'coin'
  >,
>(
  contractAddress: string,
  chainId: string,
  coin: CruxWallet.CoinType,
  tokensList: T[],
): T | undefined => {
  const normalizedAddress = contractAddress.toLowerCase()
  const normalizedChainId = chainId.toLowerCase()
  return tokensList.find(
    (token) =>
      token.coin === coin
      && token.chainId.toLowerCase() === normalizedChainId
      && token.contractAddress.toLowerCase() === normalizedAddress,
  )
}

export const findTokenBySymbol = (
  tokenSymbol: string,
  tokensList: CruxWallet.BlockchainToken[],
) => {
  return tokensList.find(
    (token) => token.symbol.toLowerCase() === tokenSymbol.toLowerCase(),
  )
}

export const findTokenByAssetId = <
  T extends Pick<
    CruxWallet.BlockchainToken,
    'contractAddress' | 'chainId' | 'tokenId' | 'coin' | 'zcashTokenType'
  >,
>(
  assetId: string,
  tokensList: T[],
) => {
  return tokensList.find((t) => getAssetIdKey(t) === assetId)
}

export const isNativeAsset = (
  token: Pick<CruxWallet.BlockchainToken, 'contractAddress'>,
) => token.contractAddress === ''

export const formatTokenBalance = (
  tokenBalanceString: string | undefined,
  selectedAsset:
    | Pick<CruxWallet.BlockchainToken, 'decimals' | 'symbol'>
    | undefined,
  decimalPlaces?: number,
): string => {
  return tokenBalanceString
    ? new Amount(tokenBalanceString ?? '')
        .divideByDecimals(selectedAsset?.decimals ?? 18)
        .formatAsAsset(decimalPlaces ?? 6, selectedAsset?.symbol ?? '')
    : ''
}

export const checkIfTokensMatch = (
  tokenOne: CruxWallet.BlockchainToken,
  tokenTwo: CruxWallet.BlockchainToken,
): boolean => {
  return (
    tokenOne.symbol.toLowerCase() === tokenTwo.symbol.toLowerCase()
    && tokenOne.contractAddress.toLowerCase()
      === tokenTwo.contractAddress.toLowerCase()
    && tokenOne.chainId === tokenTwo.chainId
    && tokenOne.tokenId === tokenTwo.tokenId
  )
}

export function filterTokensByNetworks(
  assets: CruxWallet.BlockchainToken[],
  networks: CruxWallet.NetworkInfo[],
) {
  return assets.filter((asset) =>
    networks.some(
      (network) =>
        asset.chainId === network.chainId && asset.coin === network.coin,
    ),
  )
}

export const checkIfTokenNeedsNetworkIcon = (
  network: Pick<CruxWallet.NetworkInfo, 'chainId' | 'symbol'>,
  contractAddress: string,
) => {
  return (
    contractAddress !== ''  // non-native asset
    // Checks if the network is not the official Ethereum network,
    // but uses ETH as gas.
    || getNetworkLogo(network.chainId, network.symbol)
      !== makeNativeAssetLogo(network.symbol, network.chainId)
  )
}

const idWithHashRegexp = new RegExp(/#(\d+)$/)
const idWithSpaceRegexp = new RegExp(/ (\d+)$/)

/** Attempts to remove the token-Id from the NFT name. Useful fro grouping NFTS
 * into like-kinds */
export function tokenNameToNftCollectionName(
  token: CruxWallet.BlockchainToken,
) {
  if (token.name.match(idWithHashRegexp)) {
    return token.name.replace(idWithHashRegexp, '')
  }

  if (token.name.match(idWithSpaceRegexp)) {
    return token.name.replace(idWithSpaceRegexp, '')
  }

  return token.name || token.symbol
}

export const getDeletedTokenIds = (): string[] => {
  return JSON.parse(
    localStorage.getItem(LOCAL_STORAGE_KEYS.USER_DELETED_TOKEN_IDS) || '[]',
  )
}

export const isTokenIdRemoved = (tokenId: string, removedIds: string[]) => {
  return removedIds.includes(tokenId)
}

export function makeCountCollectionAssetsInRegistry(
  collectionAssetsRegistry: Record<
    string, // collection name
    CruxWallet.BlockchainToken[]
  >,
): (
  total: number,
  currentCollectionToken: CruxWallet.BlockchainToken,
  currentIndex: number,
  array: CruxWallet.BlockchainToken[],
) => number {
  return (acc, collection) => {
    return acc + (collectionAssetsRegistry[collection.name]?.length ?? 0)
  }
}

export function groupSpamAndNonSpamNfts(nfts: CruxWallet.BlockchainToken[]) {
  const results: {
    visibleUserNonSpamNfts: CruxWallet.BlockchainToken[]
    visibleUserMarkedSpamNfts: CruxWallet.BlockchainToken[]
  } = {
    visibleUserNonSpamNfts: [],
    visibleUserMarkedSpamNfts: [],
  }
  for (const nft of nfts) {
    if (nft.isSpam) {
      results.visibleUserMarkedSpamNfts.push(nft)
    } else {
      if (nft.visible) {
        results.visibleUserNonSpamNfts.push(nft)
      }
    }
  }
  return results
}

export function getAllSpamNftsAndIds(
  userNonSpamNftIds: string[],
  hiddenNftsIds: string[],
  deletedTokenIds: string[],
  simpleHashSpamNfts: CruxWallet.BlockchainToken[],
  visibleUserMarkedSpamNfts: CruxWallet.BlockchainToken[],
) {
  // filter out NFTs user has marked not spam
  // hidden NFTs, and deleted NFTs
  const excludedNftIds = userNonSpamNftIds
    .concat(hiddenNftsIds)
    .concat(deletedTokenIds)
  const simpleHashList = simpleHashSpamNfts.filter(
    (nft) => !excludedNftIds.includes(getAssetIdKey(nft)),
  )
  const simpleHashListIds = simpleHashList.map((nft) => getAssetIdKey(nft))
  // add NFTs user has marked as NFT if they are not in the list
  // to avoid duplicates
  const fullSpamList = simpleHashList.concat(
    visibleUserMarkedSpamNfts.filter(
      (nft) => !simpleHashListIds.includes(getAssetIdKey(nft)),
    ),
  )

  return [fullSpamList, fullSpamList.map((nft) => getAssetIdKey(nft))] as const
}

export const compareTokensByName = (
  a: Pick<CruxWallet.BlockchainToken, 'name'>,
  b: Pick<CruxWallet.BlockchainToken, 'name'>,
) => a.name.localeCompare(b.name)

export function isTokenWatchOnly(
  token: CruxWallet.BlockchainToken,
  allAccounts: CruxWallet.AccountInfo[],
  tokenBalancesRegistry: TokenBalancesRegistry | null | undefined,
  spamTokenBalancesRegistry: TokenBalancesRegistry | null | undefined,
) {
  return !allAccounts.some((account) => {
    const balance = getBalance(account.accountId, token, tokenBalancesRegistry)
    const spamBalance = getBalance(
      account.accountId,
      token,
      spamTokenBalancesRegistry,
    )
    return (balance && balance !== '0') || (spamBalance && spamBalance !== '0')
  })
}

export function getTokensWithBalanceForAccounts(
  tokens: CruxWallet.BlockchainToken[],
  filteredAccounts: CruxWallet.AccountInfo[],
  allAccounts: CruxWallet.AccountInfo[],
  tokenBalancesRegistry: TokenBalancesRegistry | null | undefined,
  spamTokenBalancesRegistry: TokenBalancesRegistry | null | undefined,
  hideUnowned?: boolean,
) {
  if (hideUnowned) {
    return tokens.filter((token) => {
      return filteredAccounts.some((account) => {
        const balance = getBalance(
          account.accountId,
          token,
          tokenBalancesRegistry,
        )
        const spamBalance = getBalance(
          account.accountId,
          token,
          spamTokenBalancesRegistry,
        )
        return (
          (balance && balance !== '0') || (spamBalance && spamBalance !== '0')
        )
      })
    })
  }

  // skip balance checks if all accounts are selected
  if (filteredAccounts.length === allAccounts.length) {
    return tokens
  }

  return tokens.filter((token) => {
    return (
      filteredAccounts.some((account) => {
        const balance = getBalance(
          account.accountId,
          token,
          tokenBalancesRegistry,
        )
        const spamBalance = getBalance(
          account.accountId,
          token,
          spamTokenBalancesRegistry,
        )
        return (
          (balance && balance !== '0') || (spamBalance && spamBalance !== '0')
        )
      })
      // not owned by any account
      || !allAccounts.some((account) => {
        const balance = getBalance(
          account.accountId,
          token,
          tokenBalancesRegistry,
        )
        const spamBalance = getBalance(
          account.accountId,
          token,
          spamTokenBalancesRegistry,
        )
        return (
          (balance && balance !== '0') || (spamBalance && spamBalance !== '0')
        )
      })
    )
  })
}

export const searchNfts = (
  searchValue: string,
  items: CruxWallet.BlockchainToken[],
) => {
  if (searchValue === '') {
    return items
  }

  return items.filter((item) => {
    const tokenId = new Amount(item.tokenId).toNumber().toString()
    const searchValueLower = searchValue.toLowerCase()
    return (
      item.name.toLocaleLowerCase().includes(searchValueLower)
      || item.symbol.toLocaleLowerCase().includes(searchValueLower)
      || tokenId.includes(searchValueLower)
    )
  })
}

export const searchNftCollectionsAndGetTotalNftsFound = (
  searchValue: string,
  collections: CruxWallet.BlockchainToken[],
  collectionAssetsRegistry: Record<
    string, // collection name
    CruxWallet.BlockchainToken[]
  >,
): {
  foundCollections: CruxWallet.BlockchainToken[]
  totalNftsFound: number
} => {
  const searchValueLower = searchValue.toLowerCase().trim()

  const countCollectionAssets = makeCountCollectionAssetsInRegistry(
    collectionAssetsRegistry,
  )

  if (searchValueLower === '') {
    return {
      foundCollections: collections,
      // count all nfts in categories
      totalNftsFound: collections.reduce(countCollectionAssets, 0),
    }
  }

  const foundCollections = collections.filter((collection) => {
    // search collection name first
    if (collection.name.toLocaleLowerCase().includes(searchValueLower)) {
      return true
    }

    // search collection assets and count how many NFTs were found
    return collectionAssetsRegistry[collection.name]?.some((asset) => {
      const tokenId = new Amount(asset.tokenId).toNumber().toString()
      return (
        asset.name.toLocaleLowerCase().includes(searchValueLower)
        || asset.symbol.toLocaleLowerCase().includes(searchValueLower)
        || tokenId.includes(searchValueLower)
        || asset.contractAddress
          .toLocaleLowerCase()
          .startsWith(searchValueLower)
      )
    })
  })

  return {
    foundCollections,
    totalNftsFound: foundCollections.reduce(countCollectionAssets, 0),
  }
}

export function getTokenCollectionName(
  collectionNames: string[],
  assetIdsByCollectionNameRegistry:
    | AssetIdsByCollectionNameRegistry
    | undefined,
  token: CruxWallet.BlockchainToken,
) {
  if (!assetIdsByCollectionNameRegistry) {
    return tokenNameToNftCollectionName(token)
  }

  return (
    collectionNames.find((collectionName) => {
      return assetIdsByCollectionNameRegistry[collectionName].includes(
        // token id is not used in the collection name registry to reduce size
        getAssetIdKey({ ...token, tokenId: '' }),
      )
    }) || tokenNameToNftCollectionName(token)
  )
}

export function getCoinTypeName(coin: CruxWallet.CoinType) {
  switch (coin) {
    case CruxWallet.CoinType.FIL:
      return 'Filecoin'
    case CruxWallet.CoinType.ETH:
      return 'Ethereum'
    case CruxWallet.CoinType.SOL:
      return 'Solana'
    case CruxWallet.CoinType.BTC:
      return 'Bitcoin'
    case CruxWallet.CoinType.ZEC:
      return 'ZCash'
  }
  return ''
}

export const getDoesCoinSupportSwap = (coin: CruxWallet.CoinType) => {
  return SupportedSwapCoinTypes.includes(coin)
}

export const getDoesCoinSupportBridge = (coin: CruxWallet.CoinType) => {
  return SupportedBridgeCoinTypes.includes(coin)
}

export const getDoesTokenSupportSwap = (
  token: Pick<CruxWallet.BlockchainToken, 'coin' | 'zcashTokenType'>,
) => {
  return getDoesCoinSupportSwap(token.coin) && !isLegacyShieldedToken(token)
}

export const getDoesTokenSupportBridge = (
  token: Pick<CruxWallet.BlockchainToken, 'coin' | 'zcashTokenType'>,
) => {
  return getDoesCoinSupportBridge(token.coin) && !isLegacyShieldedToken(token)
}

export const getDoesTokenSupportDeposit = (
  token: Pick<CruxWallet.BlockchainToken, 'zcashTokenType'>,
) => {
  return !isLegacyShieldedToken(token)
}

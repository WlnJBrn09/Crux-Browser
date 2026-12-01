// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxWallet } from '../../constants/types'
import {
  ETHIcon,
  FILECOINIcon,
  SOLIcon,
  BTCIcon,
  BNBIcon,
} from '../../assets/network_token_icons/network_token_icons'

export const mockEthMainnet: CruxWallet.NetworkInfo = {
  activeRpcEndpointIndex: 0,
  blockExplorerUrls: ['https://etherscan.io', 'https://etherchain.org'],
  chainId: CruxWallet.MAINNET_CHAIN_ID,
  chainName: 'Ethereum Mainnet',
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
  decimals: 18,
  iconUrls: [ETHIcon],
  rpcEndpoints: [{ url: 'https://mainnet.infura.io/v3/' }],
  symbol: 'ETH',
  symbolName: 'Ethereum',
}

export const mockSepolia: CruxWallet.NetworkInfo = {
  activeRpcEndpointIndex: 0,
  blockExplorerUrls: ['https://sepolia.etherscan.io'],
  chainId: CruxWallet.SEPOLIA_CHAIN_ID,
  chainName: 'Sepolia Test Network',
  coin: 60,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
  decimals: 18,
  iconUrls: [ETHIcon],
  rpcEndpoints: [{ url: 'https://sepolia-infura.brave.com' }],
  symbol: 'ETH',
  symbolName: 'Ethereum',
}

export const mockFilecoinMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: 'f',
  chainName: 'Filecoin Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://calibration.node.glif.io/rpc/v0' }],
  blockExplorerUrls: ['https://filscan.io/tipset/message-detail'],
  symbol: 'FIL',
  symbolName: 'Filecoin',
  decimals: 18,
  iconUrls: [FILECOINIcon],
  coin: CruxWallet.CoinType.FIL,
  supportedKeyrings: [CruxWallet.KeyringId.kFilecoin],
}

export const mockFilecoinTestnetNetwork: CruxWallet.NetworkInfo = {
  chainId: 't',
  chainName: 'Filecoin Testnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://solana-mainnet.wallet.brave.com' }],
  blockExplorerUrls: ['https://calibration.filscan.io/tipset/message-detail'],
  symbol: 'FIL',
  symbolName: 'Filecoin',
  decimals: 18,
  iconUrls: [FILECOINIcon],
  coin: CruxWallet.CoinType.FIL,
  supportedKeyrings: [CruxWallet.KeyringId.kFilecoinTestnet],
}

export const mockSolanaMainnetNetwork: CruxWallet.NetworkInfo = {
  activeRpcEndpointIndex: 0,
  blockExplorerUrls: ['https://explorer.solana.com'],
  chainId: '0x65',
  chainName: 'Solana Mainnet Beta',
  coin: CruxWallet.CoinType.SOL,
  supportedKeyrings: [CruxWallet.KeyringId.kSolana],
  decimals: 9,
  iconUrls: [SOLIcon],
  rpcEndpoints: [{ url: 'https://api.testnet.solana.com' }],
  symbol: 'SOL',
  symbolName: 'Solana',
}

export const mockSolanaTestnetNetwork: CruxWallet.NetworkInfo = {
  chainId: '0x66',
  chainName: 'Solana Testnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://api.testnet.solana.com' }],
  blockExplorerUrls: ['https://explorer.solana.com?cluster=testnet'],
  symbol: 'SOL',
  symbolName: 'Solana',
  decimals: 9,
  iconUrls: [SOLIcon],
  coin: CruxWallet.CoinType.SOL,
  supportedKeyrings: [CruxWallet.KeyringId.kSolana],
}

export const mockBitcoinMainnet: CruxWallet.NetworkInfo = {
  activeRpcEndpointIndex: 0,
  blockExplorerUrls: ['https://bitcoin.explorer'],
  chainId: 'bitcoin_mainnet',
  chainName: 'Bitcoin Mainnet',
  coin: CruxWallet.CoinType.BTC,
  supportedKeyrings: [CruxWallet.KeyringId.kBitcoin84],
  decimals: 8,
  iconUrls: [BTCIcon],
  rpcEndpoints: [{ url: 'https://bitcoin.rpc' }],
  symbol: 'BTC',
  symbolName: 'Bitcoin',
}

export const mockBitcoinTestnet: CruxWallet.NetworkInfo = {
  activeRpcEndpointIndex: 0,
  blockExplorerUrls: ['https://bitcoin.explorer'],
  chainId: 'bitcoin_testnet',
  chainName: 'Bitcoin Testnet',
  coin: CruxWallet.CoinType.BTC,
  supportedKeyrings: [CruxWallet.KeyringId.kBitcoin84Testnet],
  decimals: 8,
  iconUrls: [BTCIcon],
  rpcEndpoints: [{ url: 'https://bitcoin.rpc/test' }],
  symbol: 'BTC',
  symbolName: 'Bitcoin',
}

export const mockBNBChainNetwork: CruxWallet.NetworkInfo = {
  chainId: '0x38',
  chainName: 'BNB Smart Chain Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://bsc-mainnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://bscscan.com'],
  symbol: 'BNB',
  symbolName: 'BNB',
  decimals: 18,
  iconUrls: [BNBIcon],
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
}

export const mockCardanoMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: 'cardano_mainnet',
  chainName: 'Cardano Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://cardano-mainnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://cexplorer.io'],
  symbol: 'ADA',
  symbolName: 'Cardano',
  decimals: 6,
  iconUrls: [],
  coin: CruxWallet.CoinType.ADA,
  supportedKeyrings: [CruxWallet.KeyringId.kCardanoMainnet],
}

export const mockNetworks: CruxWallet.NetworkInfo[] = [
  mockEthMainnet,
  mockSepolia,
  mockFilecoinMainnetNetwork,
  mockFilecoinTestnetNetwork,
  mockSolanaMainnetNetwork,
  mockSolanaTestnetNetwork,
  mockBitcoinMainnet,
  mockBNBChainNetwork,
  mockCardanoMainnetNetwork,
]

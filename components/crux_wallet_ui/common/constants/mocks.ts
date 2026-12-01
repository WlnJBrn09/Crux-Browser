// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

// types
import {
  CruxWallet,
  MeldCountry,
  MeldCryptoCurrency,
  MeldFiatCurrency,
  MeldPaymentMethod,
  SerializableTransactionInfo,
} from '../../constants/types'
import type { TokenBalancesRegistry } from '../slices/entities/token-balance.entity'

// images
import {
  ETHIcon,
  FILECOINIcon,
  SOLIcon,
} from '../../assets/network_token_icons/network_token_icons'

// mocks
import {
  mockAlgorandErc20TokenId,
  mockBasicAttentionToken,
  mockBasicAttentionTokenId,
  mockBinanceCoinErc20TokenId,
  mockBitcoinErc20TokenId,
  mockDaiTokenId,
  mockSplBasicAttentionTokenId,
  mockSplNftId,
  mockSplUSDCoinId,
  mockUSDCoinId,
  mockZrxErc20TokenId,
} from '../../stories/mock-data/mock-asset-options'

type EIP1559SerializableTransactionInfo = SerializableTransactionInfo & {
  txDataUnion: { ethTxData1559: CruxWallet.TxData1559 }
}

export const getMockedTransactionInfo =
  (): EIP1559SerializableTransactionInfo => {
    return {
      chainId: CruxWallet.MAINNET_CHAIN_ID,
      id: '1',
      fromAccountId: mockEthAccount.accountId,
      txHash: '',
      txDataUnion: {
        ethTxData1559: {
          baseData: {
            chainId: CruxWallet.MAINNET_CHAIN_ID,
            to: '0x8b52c24d6e2600bdb8dbb6e8da849ed38ab7e81f',
            value: '0x01706a99bf354000', // 103700000000000000 wei (0.1037 ETH)
            // data: new Uint8Array(0),
            data: [] as number[],
            nonce: '0x03',
            gasLimit: '0x5208', // 2100
            gasPrice: '0x22ecb25c00', // 150 Gwei
          },
          maxPriorityFeePerGas: '',
          maxFeePerGas: '',
        },
        ethTxData: {} as any,
        filTxData: undefined,
        solanaTxData: undefined,
        btcTxData: undefined,
        zecTxData: undefined,
      },
      txStatus: CruxWallet.TransactionStatus.Approved,
      txType: CruxWallet.TransactionType.Other,
      txParams: [],
      txArgs: [],
      createdTime: { msec: 0 },
      submittedTime: { msec: 0 },
      confirmedTime: { msec: 0 },
      dappOriginInfo: {
        originSpec: 'https://brave.com',
        eTldPlusOne: 'brave.com',
      },
      effectiveRecipient: '0x8b52c24d6e2600bdb8dbb6e8da849ed38ab7e81f',
      isRetriable: false,
      swapInfoDeprecated: undefined,
      swapInfo: undefined,
    }
  }

export const mockNetwork: CruxWallet.NetworkInfo = {
  chainId: '0x1',
  chainName: 'Ethereum Main Net',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://api.node.glif.io/rpc/v0' }],
  blockExplorerUrls: ['https://etherscan.io'],
  symbol: 'ETH',
  symbolName: 'Ethereum',
  decimals: 18,
  iconUrls: [ETHIcon],
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
}

export const mockFilecoinEVMMMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: '0x13a',
  chainName: 'Filecoin EVM Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://api.node.glif.io/rpc/v1' }],
  blockExplorerUrls: ['https://filfox.info/en/message'],
  symbol: 'FIL',
  symbolName: 'Filcoin',
  decimals: 18,
  iconUrls: [FILECOINIcon],
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
}

export const mockFilecoinEVMMTestnetNetwork: CruxWallet.NetworkInfo = {
  chainId: '0x4cb2f',
  chainName: 'Filecoin EVM Testnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://api.calibration.node.glif.io/rpc/v1' }],
  blockExplorerUrls: ['https://calibration.filfox.info/en/message'],
  symbol: 'FIL',
  symbolName: 'Filcoin',
  decimals: 18,
  iconUrls: [FILECOINIcon],
  coin: CruxWallet.CoinType.ETH,
  supportedKeyrings: [CruxWallet.KeyringId.kDefault],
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
  chainId: '0x65',
  chainName: 'Solana Mainnet Beta',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://api.testnet.solana.com' }],
  blockExplorerUrls: ['https://explorer.solana.com'],
  symbol: 'SOL',
  symbolName: 'Solana',
  decimals: 9,
  iconUrls: [SOLIcon],
  coin: CruxWallet.CoinType.SOL,
  supportedKeyrings: [CruxWallet.KeyringId.kSolana],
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

export const mockBtcMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: 'bitcoin_mainnet',
  chainName: 'Bitcoin Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://bitcoin-mainnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://www.blockchain.com/explorer'],
  symbol: 'BTC',
  symbolName: 'Bitcoin',
  decimals: 8,
  iconUrls: [],
  coin: CruxWallet.CoinType.BTC,
  supportedKeyrings: [CruxWallet.KeyringId.kBitcoin84],
}

export const mockZecMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: CruxWallet.Z_CASH_MAINNET,
  chainName: 'Zcash Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://zec-mainnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://3xpl.com/zcash/transaction'],
  symbol: 'ZEC',
  symbolName: 'Zcash',
  decimals: 8,
  iconUrls: [],
  coin: CruxWallet.CoinType.ZEC,
  supportedKeyrings: [CruxWallet.KeyringId.kZCashMainnet],
}

export const mockZecTestnetNetwork: CruxWallet.NetworkInfo = {
  chainId: CruxWallet.Z_CASH_TESTNET,
  chainName: 'Zcash Testnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://zec-testnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://blockexplorer.one/zcash/testnet/tx'],
  symbol: 'ZEC',
  symbolName: 'Zcash',
  decimals: 8,
  iconUrls: [],
  coin: CruxWallet.CoinType.ZEC,
  supportedKeyrings: [CruxWallet.KeyringId.kZCashTestnet],
}

export const mockPolkadotMainnetNetwork: CruxWallet.NetworkInfo = {
  chainId: CruxWallet.POLKADOT_MAINNET,
  chainName: 'Polkadot Mainnet',
  activeRpcEndpointIndex: 0,
  rpcEndpoints: [{ url: 'https://polkadot-mainnet.wallet.brave.com/' }],
  blockExplorerUrls: ['https://polkadot.subscan.io'],
  symbol: 'DOT',
  symbolName: 'Polkadot',
  decimals: 10,
  iconUrls: [],
  coin: CruxWallet.CoinType.DOT,
  supportedKeyrings: [CruxWallet.KeyringId.kPolkadotMainnet],
}

export const mockAccount: CruxWallet.AccountInfo = {
  name: 'mockAccountName',
  address: '0x00c0f72E601C31DEb7890612cB92Ac0Fb7090EB0',
  accountId: {
    coin: CruxWallet.CoinType.ETH,
    keyringId: CruxWallet.KeyringId.kDefault,
    kind: CruxWallet.AccountKind.kDerived,
    address: '0x00c0f72E601C31DEb7890612cB92Ac0Fb7090EB0',
    accountIndex: 0,
    uniqueKey: 'unique_key_0x00c0f72E601C31DEb7890612cB92Ac0Fb7090EB0',
  },
  hardware: undefined,
}

export const mockBtcAccount: CruxWallet.AccountInfo = {
  name: 'mockBtcAccountName',
  address: 'bc1q4500000000000000000',
  accountId: {
    coin: CruxWallet.CoinType.BTC,
    keyringId: CruxWallet.KeyringId.kBitcoin84,
    kind: CruxWallet.AccountKind.kDerived,
    address: 'bc1q4500000000000000000',
    accountIndex: 0,
    uniqueKey: 'unique_key_bc1q4500000000000000000',
  },
  hardware: undefined,
}

export const mockZecAccount: CruxWallet.AccountInfo = {
  name: 'mockZecAccountName',
  address: 'zCash-address',
  accountId: {
    coin: CruxWallet.CoinType.ZEC,
    keyringId: CruxWallet.KeyringId.kZCashMainnet,
    kind: CruxWallet.AccountKind.kDerived,
    address: 'zCash-address',
    accountIndex: 0,
    uniqueKey: 'unique_key_zCash-address',
  },
  hardware: undefined,
}

export const mockEthAccount: CruxWallet.AccountInfo = {
  hardware: undefined,
  name: 'mockEthAccountName',
  address: '0xf81229FE54D8a20fBc1e1e2a3451D1c7489437Db',
  accountId: {
    coin: CruxWallet.CoinType.ETH,
    keyringId: CruxWallet.KeyringId.kDefault,
    kind: CruxWallet.AccountKind.kDerived,
    address: '0xf81229FE54D8a20fBc1e1e2a3451D1c7489437Db',
    accountIndex: 0,
    uniqueKey: 'unique_key_0xf81229FE54D8a20fBc1e1e2a3451D1c7489437Db',
  },
}

export const mockSolanaAccount: CruxWallet.AccountInfo = {
  name: 'MockSolanaAccount',
  address: '5sDWP4vCRgDrGsmS1RRuWGRWKo5mhP5wKw8RNqK6zRez',
  accountId: {
    coin: CruxWallet.CoinType.SOL,
    keyringId: CruxWallet.KeyringId.kSolana,
    kind: CruxWallet.AccountKind.kDerived,
    address: '5sDWP4vCRgDrGsmS1RRuWGRWKo5mhP5wKw8RNqK6zRez',
    accountIndex: 0,
    uniqueKey: 'unique_key_5sDWP4vCRgDrGsmS1RRuWGRWKo5mhP5wKw8RNqK6zRez',
  },
  hardware: undefined,
}

export const mockFilecoinAccount: CruxWallet.AccountInfo = {
  name: 'MockFilecoinAccount',
  address: 't1alebc2ujfh4kuxs5bvzmx5b2w5ixrqrl3ni5rti',
  accountId: {
    coin: CruxWallet.CoinType.FIL,
    keyringId: CruxWallet.KeyringId.kFilecoinTestnet,
    kind: CruxWallet.AccountKind.kDerived,
    address: 't1alebc2ujfh4kuxs5bvzmx5b2w5ixrqrl3ni5rti',
    accountIndex: 0,
    uniqueKey: 'unique_key_t1alebc2ujfh4kuxs5bvzmx5b2w5ixrqrl3ni5rti',
  },
  hardware: undefined,
}

export const mockBitcoinAccount: CruxWallet.AccountInfo = {
  name: 'MockBitcoinAccount',
  address: '',
  accountId: {
    coin: CruxWallet.CoinType.BTC,
    keyringId: CruxWallet.KeyringId.kBitcoin84,
    kind: CruxWallet.AccountKind.kDerived,
    address: '',
    accountIndex: 0,
    uniqueKey: 'unique_key_MockBitcoinAccount',
  },
  hardware: undefined,
}

export const mockBitcoinTestnetAccount: CruxWallet.AccountInfo = {
  name: 'MockBitcoinTestnetAccount',
  address: '',
  accountId: {
    coin: CruxWallet.CoinType.BTC,
    keyringId: CruxWallet.KeyringId.kBitcoin84Testnet,
    kind: CruxWallet.AccountKind.kDerived,
    address: '',
    accountIndex: 0,
    uniqueKey: 'unique_key_MockBitcoinTestnetAccount',
  },
  hardware: undefined,
}

export const mockCardanoAccount: CruxWallet.AccountInfo = {
  name: 'mockAdaAccountName',
  address: '',
  accountId: {
    coin: CruxWallet.CoinType.ADA,
    keyringId: CruxWallet.KeyringId.kCardanoMainnet,
    kind: CruxWallet.AccountKind.kDerived,
    address: '',
    accountIndex: 0,
    uniqueKey: '1_0_0_0',
  },
  hardware: undefined,
}

export const mockPolkadotAccount: CruxWallet.AccountInfo = {
  name: 'mockDotAccountName',
  address: '5GrwvaEF5zXb26Fz9rcQpDWS57CtERHpNehXCPcNoHGKutQY',
  accountId: {
    coin: CruxWallet.CoinType.DOT,
    keyringId: CruxWallet.KeyringId.kPolkadotMainnet,
    kind: CruxWallet.AccountKind.kDerived,
    address: '',
    accountIndex: 0,
    uniqueKey: '354_14_0_0',
  },
  hardware: undefined,
}

export const mockSpotPriceRegistry: CruxWallet.AssetPrice[] = [
  {
    coin: CruxWallet.CoinType.ETH,
    chainId: '0x1',
    address: '0x0000000000000000000000000000000000000000',
    price: '4000',
    percentageChange24h: 'mockValue',
    vsCurrency: 'USD',
    cacheStatus: CruxWallet.Gate3CacheStatus.kHit,
    source: CruxWallet.AssetPriceSource.kCoingecko,
  },
  {
    coin: CruxWallet.CoinType.ETH,
    chainId: '0x1',
    address: '0x0000000000000000000000000000000000000000',
    price: '100',
    percentageChange24h: 'mockValue',
    vsCurrency: 'USD',
    cacheStatus: CruxWallet.Gate3CacheStatus.kHit,
    source: CruxWallet.AssetPriceSource.kCoingecko,
  },
  {
    coin: CruxWallet.CoinType.ETH,
    chainId: '0x1',
    address: mockBasicAttentionToken.contractAddress,
    price: '0.88',
    percentageChange24h: 'mockValue',
    vsCurrency: 'USD',
    cacheStatus: CruxWallet.Gate3CacheStatus.kHit,
    source: CruxWallet.AssetPriceSource.kCoingecko,
  },
]

export const mockAddresses: string[] = [
  '0xea674fdde714fd979de3edf0f56aa9716b898ec8',
  '0xdbf41e98f541f19bb044e604d2520f3893eefc79',
  '0xcee177039c99d03a6f74e95bbba2923ceea43ea2',
]

export const mockFilAddresses: string[] = [
  't1lqarsh4nkg545ilaoqdsbtj4uofplt6sto26ziy',
  'f1lqarsh4nkg545ilaoqdsbtj4uofplt6sto26ziy',
  't3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3jpu3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
  'f3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3jpu3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
]

export const mockFilInvalilAddresses: string[] = [
  '',
  't1lqarsh4nkg545ilaoqdsbtj4uofplt6sto2ziy',
  'f1lqarsh4nkg545ilaoqdsbtj4uofplt6sto2f6ziy',
  't3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3ju3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
  'f3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3jfpu3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
  'a1lqarsh4nkg545ilaoqdsbtj4uofplt6sto26ziy',
  'b1lqarsh4nkg545ilaoqdsbtj4uofplt6sto26ziy',
  'c3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3jpu3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
  'd3wv3u6pmfi3j6pf3fhjkch372pkyg2tgtlb3jpu3eo6mnt7ttsft6x2xr54ct7fl2oz4o4tpa4mvigcrayh4a',
]

export const mockSolDappSignTransactionRequest: //
CruxWallet.SignSolTransactionsRequest = {
  dappOriginInfo: {
    originSpec: 'https://f40y4d.csb.app',
    eTldPlusOne: 'csb.app',
  },
  id: 0,
  fromAccountId: mockSolanaAccount.accountId,
  txDatas: [
    {
      recentBlockhash: 'B7Kg79jDm48LMdB4JB2hu82Yfsuz5xYm2cQDBYmKdDSn',
      lastValidBlockHeight: 0 as unknown as bigint,
      feePayer: mockSolanaAccount.address,
      toWalletAddress: '',
      tokenAddress: '',
      lamports: 0 as unknown as bigint,
      amount: 0 as unknown as bigint,
      txType: 12,
      instructions: [
        {
          programId: '11111111111111111111111111111111',
          accountMetas: [
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
          ],
          data: [2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0],
          decodedData: undefined,
        },
      ],
      version: CruxWallet.SolanaMessageVersion.kLegacy,
      messageHeader: {
        numRequiredSignatures: 1,
        numReadonlySignedAccounts: 0,
        numReadonlyUnsignedAccounts: 1,
      },
      staticAccountKeys: [
        mockSolanaAccount.address,
        '11111111111111111111111111111111',
      ],
      addressTableLookups: [],
      sendOptions: undefined,
      signTransactionParam: undefined,
      feeEstimation: undefined,
    },
  ],
  rawMessages: [[1, 2, 3]],
  chainId: {
    chainId: CruxWallet.SOLANA_MAINNET,
    coin: CruxWallet.CoinType.SOL,
  },
}

// CruxWallet.TransactionInfo (selectedPendingTransaction)
export const mockSolDappSignAndSendTransactionRequest: //
SerializableTransactionInfo = {
  chainId: '0x67',
  id: 'e1eae32d-5bc2-40ac-85e5-2a4a5fbe8a5f',
  fromAccountId: mockSolanaAccount.accountId,
  txHash: '',
  txDataUnion: {
    ethTxData: undefined,
    ethTxData1559: undefined,
    filTxData: undefined,
    btcTxData: undefined,
    zecTxData: undefined,
    solanaTxData: {
      recentBlockhash: 'C115cyMDVoGGYNd4r8vFy5qPJEUdoJQQCXMYYKQTQimn',
      lastValidBlockHeight: '0',
      feePayer: mockSolanaAccount.address,
      toWalletAddress: '',
      tokenAddress: '',
      lamports: '0',
      amount: '0',
      txType: 11,
      instructions: [
        {
          programId: '11111111111111111111111111111111',
          accountMetas: [
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: { val: 1 },
              isSigner: true,
              isWritable: true,
            },
          ],
          data: [2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0],
          decodedData: {
            accountParams: [
              {
                localizedName: 'From',
                name: CruxWallet.FROM_ACCOUNT,
              },
              {
                localizedName: 'To',
                name: CruxWallet.TO_ACCOUNT,
              },
            ],
            instructionType: CruxWallet.SolanaSystemInstruction.kTransfer,
            params: [
              {
                localizedName: 'lamports',
                name: CruxWallet.LAMPORTS,
                value: '1',
                type: CruxWallet.SolanaInstructionParamType.kUint64,
              },
            ],
          },
        },
      ],
      version: CruxWallet.SolanaMessageVersion.kLegacy,
      messageHeader: {
        numRequiredSignatures: 1,
        numReadonlySignedAccounts: 0,
        numReadonlyUnsignedAccounts: 1,
      },
      staticAccountKeys: [
        mockSolanaAccount.address,
        '11111111111111111111111111111111',
      ],
      addressTableLookups: [],
      sendOptions: undefined,
      signTransactionParam: undefined,
      feeEstimation: undefined,
    },
  },
  txStatus: 0,
  txType: 11,
  txParams: [],
  txArgs: [],
  createdTime: { msec: 1654540245386 },
  submittedTime: { msec: 0 },
  confirmedTime: { msec: 0 },
  dappOriginInfo: {
    originSpec: 'https://f40y4d.csb.app',
    eTldPlusOne: 'csb.app',
  },
  effectiveRecipient: undefined,
  isRetriable: false,
  swapInfoDeprecated: undefined,
  swapInfo: undefined,
}

export const mockSolDappSignAllTransactionsRequest: //
CruxWallet.SignSolTransactionsRequest = {
  dappOriginInfo: {
    originSpec: 'https://f40y4d.csb.app',
    eTldPlusOne: 'csb.app',
  },
  id: 3,
  fromAccountId: mockSolanaAccount.accountId,
  txDatas: [
    {
      recentBlockhash: '8Yq6DGZBh9oEJsCVhUjTqN9kPiLoeYJ7J4n9TnpPYjqW',
      lastValidBlockHeight: 0 as unknown as bigint,
      feePayer: mockSolanaAccount.address,
      toWalletAddress: '',
      tokenAddress: '',
      lamports: 0 as unknown as bigint,
      amount: 0 as unknown as bigint,
      txType: 12,
      instructions: [
        {
          programId: '11111111111111111111111111111111',
          accountMetas: [
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
          ],
          data: [2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0],
          decodedData: undefined,
        },
      ],
      version: CruxWallet.SolanaMessageVersion.kLegacy,
      messageHeader: {
        numRequiredSignatures: 1,
        numReadonlySignedAccounts: 0,
        numReadonlyUnsignedAccounts: 1,
      },
      staticAccountKeys: [
        mockSolanaAccount.address,
        '11111111111111111111111111111111',
      ],
      addressTableLookups: [],
      sendOptions: undefined,
      signTransactionParam: undefined,
      feeEstimation: undefined,
    },
    {
      recentBlockhash: '8Yq6DGZBh9oEJsCVhUjTqN9kPiLoeYJ7J4n9TnpPYjqW',
      lastValidBlockHeight: 0 as unknown as bigint,
      feePayer: mockSolanaAccount.address,
      toWalletAddress: '',
      tokenAddress: '',
      lamports: 0 as unknown as bigint,
      amount: 0 as unknown as bigint,
      txType: 12,
      instructions: [
        {
          programId: '11111111111111111111111111111111',
          accountMetas: [
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
            {
              pubkey: mockSolanaAccount.address,
              addrTableLookupIndex: undefined,
              isSigner: true,
              isWritable: true,
            },
          ],
          data: [2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0],
          decodedData: undefined,
        },
      ],
      version: CruxWallet.SolanaMessageVersion.kLegacy,
      messageHeader: {
        numRequiredSignatures: 1,
        numReadonlySignedAccounts: 0,
        numReadonlyUnsignedAccounts: 1,
      },
      staticAccountKeys: [
        mockSolanaAccount.address,
        '11111111111111111111111111111111',
      ],
      addressTableLookups: [],
      sendOptions: undefined,
      signTransactionParam: undefined,
      feeEstimation: undefined,
    },
  ],
  rawMessages: [[1]],
  chainId: {
    chainId: CruxWallet.SOLANA_MAINNET,
    coin: CruxWallet.CoinType.SOL,
  },
}

export const mockSignCardanoTransactionRequest: //
CruxWallet.SignCardanoTransactionRequest = {
  dappOriginInfo: {
    originSpec: 'https://f40y4d.csb.app',
    eTldPlusOne: 'csb.app',
  },
  id: 3,
  accountId: mockCardanoAccount.accountId,
  chainId: {
    chainId: CruxWallet.CARDANO_MAINNET,
    coin: CruxWallet.CoinType.ADA,
  },
  rawTxData:
    '84a40081825820a7b4c1021fa375a4fccb1ac1b3bb01743b3989b5eb732cc6240a'
    + 'dd8c71edb9250001828258390144e5e8699ab31de351be61dfeb7c220eff61d29d'
    + '9c88ca9d1599b36deb20324c1f3c7c6a216e551523ff7ef4e784f3fde3606a5bac'
    + 'e785391a0098968082583901e057e6ff439d606a3e6c47a00b867734098461b83a'
    + 'd9943242b6bc04b7b276465449b932964b6173bc9f38a87677136918dc79f746c1'
    + 'c21d1a017286c0021a0002917d031a08ed50c4a10081825820e68ca46554098776'
    + 'f19f1433da96a108ea8bdda693fb1bea748f89adbfa7c2af58404dd83381fdc64b'
    + '6123f193e23c983a99c979a1af44b1bda5ea15d06cf7364161b7b3609bca439b62'
    + 'e232731fb5290c495601cf40b358f915ade8bcff1eb7b802f5f6',
  detailsJson: JSON.stringify({
    inputs: [
      {
        txHash:
          'a7b4c1021fa375a4fccb1ac1b3bb01743b3989b5eb732cc6240add8c71edb925',
        index: '0',
        value: '10000000',
        tokens: [],
        address:
          'addr1q9zwt6rfn2e3mc63hesal6muyg807cwjnkwg3j5azkvmxm0tyqeyc8eu034zzmj'
          + '4z53l7lh5u7z08l0rvp49ht88s5uskl6tsl',
      },
    ],
    outputs: [
      {
        address:
          'addr1qy8ampwn98c9y6gcea9cturevw2njm9pcs8apt8aunljymuy88wktx2awyus6hc'
          + 'cdu76k3n6gjvkvl3zunyc47k4tgns5k87m6',
        value: '10000000',
        tokens: [],
      },
    ],
  }),
}

export type NativeAssetBalanceRegistry = Record<
  string, // account address
  | Record<
      string, // chainId
      string // balance
    >
  | undefined
>

export const mockNativeBalanceRegistry: NativeAssetBalanceRegistry = {
  [mockAccount.address]: {
    [CruxWallet.BITCOIN_MAINNET]: '0',
    [CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID]: '836',
    [CruxWallet.FILECOIN_MAINNET]: '0',
    [CruxWallet.MAINNET_CHAIN_ID]: '12312',
    [CruxWallet.SOLANA_MAINNET]: '0',
    // Secondary Networks
    [CruxWallet.ARBITRUM_MAINNET_CHAIN_ID]: '2322',
    [CruxWallet.ARBITRUM_NOVA_CHAIN_ID]: '45100002',
    [CruxWallet.AURORA_MAINNET_CHAIN_ID]: '4326',
    [CruxWallet.AVALANCHE_MAINNET_CHAIN_ID]: '345',
    [CruxWallet.BASE_MAINNET_CHAIN_ID]: '56453455',
    [CruxWallet.BNB_SMART_CHAIN_MAINNET_CHAIN_ID]: '444',
    [CruxWallet.CELO_MAINNET_CHAIN_ID]: '55851',
    [CruxWallet.FANTOM_MAINNET_CHAIN_ID]: '1',
    [CruxWallet.GNOSIS_CHAIN_ID]: '440502',
    [CruxWallet.NEON_EVM_MAINNET_CHAIN_ID]: '222',
    [CruxWallet.OPTIMISM_MAINNET_CHAIN_ID]: '567',
    [CruxWallet.POLYGON_MAINNET_CHAIN_ID]: '111',
    [CruxWallet.POLYGON_ZKEVM_CHAIN_ID]: '98094343',
    [CruxWallet.ZK_SYNC_ERA_CHAIN_ID]: '2621',
    // Test Networks
    [CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID]: '0',
    [CruxWallet.SEPOLIA_CHAIN_ID]: '7798',
    // Other
    [CruxWallet.GODWOKEN_CHAIN_ID]: '777',
    [CruxWallet.PALM_CHAIN_ID]: '2',
  },
  [mockEthAccount.address]: {
    [CruxWallet.BITCOIN_MAINNET]: '0',
    [CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID]: '22',
    [CruxWallet.FILECOIN_MAINNET]: '3111',
    [CruxWallet.MAINNET_CHAIN_ID]: '33214',
    [CruxWallet.SOLANA_MAINNET]: '0',
    // Secondary Networks
    [CruxWallet.ARBITRUM_MAINNET_CHAIN_ID]: '1221',
    [CruxWallet.ARBITRUM_NOVA_CHAIN_ID]: '251002',
    [CruxWallet.AURORA_MAINNET_CHAIN_ID]: '1111',
    [CruxWallet.AVALANCHE_MAINNET_CHAIN_ID]: '565',
    [CruxWallet.BASE_MAINNET_CHAIN_ID]: '4444',
    [CruxWallet.BNB_SMART_CHAIN_MAINNET_CHAIN_ID]: '2122',
    [CruxWallet.CELO_MAINNET_CHAIN_ID]: '1',
    [CruxWallet.FANTOM_MAINNET_CHAIN_ID]: '0',
    [CruxWallet.GNOSIS_CHAIN_ID]: '2',
    [CruxWallet.NEON_EVM_MAINNET_CHAIN_ID]: '0',
    [CruxWallet.OPTIMISM_MAINNET_CHAIN_ID]: '2',
    [CruxWallet.POLYGON_MAINNET_CHAIN_ID]: '55',
    [CruxWallet.POLYGON_ZKEVM_CHAIN_ID]: '666',
    [CruxWallet.ZK_SYNC_ERA_CHAIN_ID]: '5377',
    // Test Networks
    [CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID]: '1',
    [CruxWallet.SEPOLIA_CHAIN_ID]: '9',
    // Other
    [CruxWallet.GODWOKEN_CHAIN_ID]: '727',
    [CruxWallet.PALM_CHAIN_ID]: '1',
  },
  [mockSolanaAccount.address]: {
    [CruxWallet.SOLANA_MAINNET]: '7432',
  },
  [mockSolanaAccount.address]: {
    [CruxWallet.SOLANA_MAINNET]: '45434545435',
  },
  [mockFilecoinAccount.address]: {
    [CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID]: '34598722',
    [CruxWallet.FILECOIN_MAINNET]: '345545',
    [CruxWallet.MAINNET_CHAIN_ID]: '1000',
    // Secondary Networks
    [CruxWallet.ARBITRUM_MAINNET_CHAIN_ID]: '1000',
    [CruxWallet.ARBITRUM_NOVA_CHAIN_ID]: '3000',
    [CruxWallet.POLYGON_MAINNET_CHAIN_ID]: '330',
    // Test Networks
    [CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID]: '220',
    [CruxWallet.SEPOLIA_CHAIN_ID]: '5550',
    // Other
    [CruxWallet.GODWOKEN_CHAIN_ID]: '40',
    [CruxWallet.PALM_CHAIN_ID]: '70',
  },
  [mockFilecoinAccount.address]: {
    [CruxWallet.FILECOIN_ETHEREUM_MAINNET_CHAIN_ID]: '2334',
    [CruxWallet.FILECOIN_MAINNET]: '35',
    [CruxWallet.MAINNET_CHAIN_ID]: '220',
    // Secondary Networks
    [CruxWallet.ARBITRUM_MAINNET_CHAIN_ID]: '600',
    [CruxWallet.ARBITRUM_NOVA_CHAIN_ID]: '400',
    [CruxWallet.POLYGON_MAINNET_CHAIN_ID]: '30',
    // Test Networks
    [CruxWallet.FILECOIN_ETHEREUM_TESTNET_CHAIN_ID]: '20',
    [CruxWallet.SEPOLIA_CHAIN_ID]: '50',
    // Other
    [CruxWallet.GODWOKEN_CHAIN_ID]: '4',
    [CruxWallet.PALM_CHAIN_ID]: '7',
  },
}

export const mockTokenBalanceRegistry: TokenBalancesRegistry = {
  accounts: {
    [mockAccount.accountId.uniqueKey]: {
      chains: {
        [CruxWallet.MAINNET_CHAIN_ID]: {
          tokenBalances: {
            [mockBasicAttentionTokenId]: '111',
            [mockBinanceCoinErc20TokenId]: '222',
            [mockBitcoinErc20TokenId]: '333',
            [mockAlgorandErc20TokenId]: '444',
            [mockZrxErc20TokenId]: '555',
            [mockDaiTokenId]: '666',
            [mockUSDCoinId]: '777',
          },
        },
      },
    },
    [mockEthAccount.accountId.uniqueKey]: {
      chains: {
        [CruxWallet.MAINNET_CHAIN_ID]: {
          tokenBalances: {
            [mockBasicAttentionTokenId]: '11',
            [mockBinanceCoinErc20TokenId]: '22',
            [mockBitcoinErc20TokenId]: '33',
            [mockAlgorandErc20TokenId]: '44',
            [mockZrxErc20TokenId]: '55',
            [mockDaiTokenId]: '66',
            [mockUSDCoinId]: '77',
          },
        },
      },
    },
    [mockSolanaAccount.accountId.uniqueKey]: {
      chains: {
        [CruxWallet.SOLANA_MAINNET]: {
          tokenBalances: {
            [mockSplNftId]: '1',
            [mockSplUSDCoinId]: '14444',
            [mockSplBasicAttentionTokenId]: '99999',
          },
        },
      },
    },
    [mockFilecoinAccount.accountId.uniqueKey]: {
      chains: {
        [CruxWallet.FILECOIN_MAINNET]: {
          tokenBalances: {},
        },
      },
    },
  },
}

export const mockMeldFiatCurrency: MeldFiatCurrency = {
  currencyCode: 'USD',
  name: 'United States Dollar',
  symbolImageUrl: '',
}

export const mockMeldFiatCurrencies: MeldFiatCurrency[] = [
  {
    'currencyCode': 'AFN',
    'name': 'Afghani',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/AFN/symbol.png',
  },
  {
    'currencyCode': 'DZD',
    'name': 'Algerian Dinar',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/DZD/symbol.png',
  },
  {
    'currencyCode': 'ARS',
    'name': 'Argentine Peso',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/ARS/symbol.png',
  },
  {
    'currencyCode': 'AMD',
    'name': 'Armenian Dram',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/AMD/symbol.png',
  },
  {
    'currencyCode': 'AWG',
    'name': 'Aruban Florin',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/AWG/symbol.png',
  },
  {
    'currencyCode': 'AUD',
    'name': 'Australian Dollar',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/AUD/symbol.png',
  },
  {
    'currencyCode': 'AZN',
    'name': 'Azerbaijan Manat',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/AZN/symbol.png',
  },
  {
    'currencyCode': 'BSD',
    'name': 'Bahamian Dollar',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/BSD/symbol.png',
  },
  {
    'currencyCode': 'BHD',
    'name': 'Bahraini Dinar',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/BHD/symbol.png',
  },
  {
    'currencyCode': 'THB',
    'name': 'Baht',
    'symbolImageUrl': 'https://images-currency.meld.io/fiat/THB/symbol.png',
  },
]

export const mockMeldCryptoCurrencies: MeldCryptoCurrency[] = [
  {
    'coin': CruxWallet.CoinType.ETH,
    'chainId': '0x1',
    'symbol': '00',
    'currencyCode': '00',
    'name': '00 Token',
    'chainCode': 'ETH',
    'contractAddress': undefined,
    'symbolImageUrl': 'https://images-currency.meld.io/crypto/00/symbol.png',
  },
  {
    'coin': CruxWallet.CoinType.ETH,
    'chainId': '0x1',
    'symbol': 'ZRX',
    'currencyCode': 'ZRX',
    'name': '0x',
    'chainCode': 'ETH',
    'contractAddress': '0xe41d2489571d322189246dafa5ebde1f4699f498',
    'symbolImageUrl': 'https://images-currency.meld.io/crypto/ZRX/symbol.png',
  },
  {
    'coin': CruxWallet.CoinType.ETH,
    'chainId': '0xfa',
    'symbol': 'OXD',
    'currencyCode': 'OXD_FTM',
    'name': '0xDAO',
    'chainCode': 'FTM',
    'contractAddress': undefined,
    'symbolImageUrl':
      'https://images-currency.meld.io/crypto/OXD_FTM/symbol.png',
  },
  {
    'coin': CruxWallet.CoinType.ETH,
    'chainId': '0x1',
    'symbol': '1INCH',
    'currencyCode': '1INCH',
    'name': '1inch',
    'chainCode': 'ETH',
    'contractAddress': '0x111111111117dc0aa78b770fa6a738034120c302',
    'symbolImageUrl': 'https://images-currency.meld.io/crypto/1INCH/symbol.png',
  },
  {
    'coin': CruxWallet.CoinType.ETH,
    'chainId': '0x38',
    'symbol': '1INCH',
    'currencyCode': '1INCH_BSC',
    'name': '1inch',
    'chainCode': 'BSC',
    'contractAddress': '0x111111111117dc0aa78b770fa6a738034120c302',
    'symbolImageUrl':
      'https://images-currency.meld.io/crypto/1INCH_BSC/symbol.png',
  },
]

export const mockMeldCryptoQuotes = [
  {
    'transactionType': 'CRYPTO_PURCHASE',
    'exchangeRate': '3355.431',
    'transactionFee': '4.99',
    'sourceCurrencyCode': 'USD',
    'sourceAmount': '100',
    'sourceAmountWithoutFee': '93.23',
    'fiatAmountWithoutFees': '93.23',
    'totalFee': '6.77',
    'networkFee': '0.78',
    'paymentMethod': 'CREDIT_DEBIT_CARD',
    'destinationCurrencyCode': 'ETH',
    'destinationAmount': '0.02980243',
    'destinationAmountWithoutFees': undefined,
    'customerScore': '20.0',
    'serviceProvider': 'TRANSAK',
    'countryCode': 'US',
  },
]

export const mockServiceProviders = [
  {
    'name': 'Transak',
    'serviceProvider': 'TRANSAK',
    'status': 'LIVE',
    'webSiteUrl': 'https://transak.com',
    'categories': ['CRYPTO_OFFRAMP', 'CRYPTO_ONRAMP'],
    'categoryStatuses': {
      'CRYPTO_OFFRAMP': 'LIVE',
      'CRYPTO_ONRAMP': 'LIVE',
    },
    'darkShortUrl':
      'https://images-serviceprovider.meld.io/TRANSAK/short_logo_dark.png',
    'lightShortUrl':
      'https://images-serviceprovider.meld.io/TRANSAK/short_logo_light.png',
  },
]

export const mockMeldCountries = [
  {
    'countryCode': 'AF',
    'name': 'Afghanistan',
  },
  {
    'countryCode': 'AL',
    'name': 'Albania',
  },
  {
    'countryCode': 'DZ',
    'name': 'Algeria',
  },
  {
    'countryCode': 'AS',
    'name': 'American Samoa',
  },
  {
    'countryCode': 'AD',
    'name': 'Andorra',
  },
] as MeldCountry[]

export const mockMeldPaymentMethods = [
  {
    'paymentMethod': 'APPLE_PAY',
    'name': 'Apple Pay',
    'paymentType': 'MOBILE_WALLET',
    'darkUrl': 'https://images-paymentMethod.meld.io/APPLE_PAY/logo_dark.png',
    'lightUrl': 'https://images-paymentMethod.meld.io/APPLE_PAY/logo_light.png',
  },
  {
    'paymentMethod': 'CREDIT_DEBIT_CARD',
    'name': 'Credit & Debit Card',
    'paymentType': 'CARD',
    'darkUrl':
      'https://images-paymentMethod.meld.io/CREDIT_DEBIT_CARD/logo_dark.png',
    'lightUrl':
      'https://images-paymentMethod.meld.io/CREDIT_DEBIT_CARD/logo_light.png',
  },
  {
    'paymentMethod': 'FAST',
    'name': 'FAST',
    'paymentType': 'BANK_TRANSFER',
    'darkUrl': 'https://images-paymentMethod.meld.io/FAST/logo_dark.png',
    'lightUrl': 'https://images-paymentMethod.meld.io/FAST/logo_light.png',
  },
  {
    'paymentMethod': 'NG_BANK_TRANSFER',
    'name': 'Local Manual Bank Transfer',
    'paymentType': 'BANK_TRANSFER',
    'darkUrl':
      'https://images-paymentMethod.meld.io/NG_BANK_TRANSFER/logo_dark.png',
    'lightUrl':
      'https://images-paymentMethod.meld.io/NG_BANK_TRANSFER/logo_light.png',
  },
  {
    'paymentMethod': 'SEPA',
    'name': 'SEPA',
    'paymentType': 'BANK_TRANSFER',
    'darkUrl': 'https://images-paymentMethod.meld.io/SEPA/logo_dark.png',
    'lightUrl': 'https://images-paymentMethod.meld.io/SEPA/logo_light.png',
  },
  {
    'paymentMethod': 'SPEI',
    'name': 'SPEI',
    'paymentType': 'BANK_TRANSFER',
    'darkUrl': 'https://images-paymentMethod.meld.io/SPEI/logo_dark.png',
    'lightUrl': 'https://images-paymentMethod.meld.io/SPEI/logo_light.png',
  },
] as MeldPaymentMethod[]

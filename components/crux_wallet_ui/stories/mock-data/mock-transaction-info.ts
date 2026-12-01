// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

// Types
import {
  CruxWallet,
  MaxPriorityFeeOptionType,
  SerializableTransactionInfo,
  StorybookCoinTypes,
  StorybookTransactionTypes,
} from '../../constants/types'
import { deserializeTransaction } from '../../utils/model-serialization-utils'
import {
  FileCoinTransactionInfo,
  ParsedTransaction,
  parseTransactionWithPrices,
} from '../../utils/tx-utils'

// Mocks
import {
  mockAccount,
  mockEthAccount,
  mockBtcAccount,
  mockFilecoinAccount,
  mockSolanaAccount,
  mockSpotPriceRegistry,
  mockZecAccount,
} from '../../common/constants/mocks'
import { mockOriginInfo, mockUniswapOriginInfo } from './mock-origin-info'
import {
  mockBasicAttentionToken,
  mockErc20TokensList,
  mockUSDCoin,
} from './mock-asset-options'
import { LiFiExchangeProxy } from '../../common/constants/registry'
import { mockEthMainnet } from './mock-networks'

export const mockTransactionInfo: SerializableTransactionInfo = {
  fromAccountId: mockAccount.accountId,
  chainId: CruxWallet.MAINNET_CHAIN_ID,
  id: '465a4d6646-kjlwf665',
  txArgs: ['0x0d8775f648430679a709e98d2b0cb6250d2887ef', '0x15ddf09c97b0000'],
  txDataUnion: {
    ethTxData1559: {
      baseData: {
        chainId: '0x1',
        nonce: '0x1',
        gasPrice: '100000000',
        gasLimit: '122665', // wei
        to: mockBasicAttentionToken.contractAddress,
        value: '0x15ddf09c97b0000',
        data: Array.from(new Uint8Array(24)),
      },
      maxPriorityFeePerGas: '80410000', // (0.08041 gwei)
      maxFeePerGas: '3600000000', // (3.6 gwei)
    },
    ethTxData: undefined,
    solanaTxData: undefined,
    filTxData: undefined,
    btcTxData: undefined,
    zecTxData: undefined,
  },
  txHash:
    '0xab834bab0000000000000000000000007be8076f4ea4a4ad08075c2508e481d6c946d12b00000000000000000000000073a29a1da971497',
  txStatus: CruxWallet.TransactionStatus.Unapproved,
  txParams: ['address', 'amount'],
  txType: CruxWallet.TransactionType.ERC20Transfer,
  createdTime: { msec: 0 },
  submittedTime: { msec: 0 },
  confirmedTime: { msec: 0 },
  dappOriginInfo: mockUniswapOriginInfo,
  effectiveRecipient: '0x0d8775f648430679a709e98d2b0cb6250d2887ef',
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockSolanaTransactionInfo: SerializableTransactionInfo = {
  chainId: CruxWallet.SOLANA_MAINNET,
  fromAccountId: mockSolanaAccount.accountId,
  id: 'sol-tx',
  txArgs: [],
  txDataUnion: {
    ethTxData1559: undefined,
    ethTxData: undefined,
    solanaTxData: {
      addressTableLookups: [],
      amount: '',
      feePayer: '',
      instructions: [],
      lamports: '100',
      lastValidBlockHeight: '1',
      messageHeader: {
        numReadonlySignedAccounts: 1,
        numReadonlyUnsignedAccounts: 1,
        numRequiredSignatures: 1,
      },
      recentBlockhash: '1',
      sendOptions: {
        preflightCommitment: '',
        skipPreflight: undefined,
        maxRetries: { maxRetries: 1 },
      },
      signTransactionParam: {
        encodedSerializedMsg: '',
        signatures: [],
      },
      feeEstimation: undefined,
      tokenAddress: '',
      staticAccountKeys: [],
      toWalletAddress: mockSolanaAccount.address,
      txType: CruxWallet.TransactionType.SolanaSPLTokenTransfer,
      version: 1,
    },
    filTxData: undefined,
    btcTxData: undefined,
    zecTxData: undefined,
  },
  txHash:
    '0xab834bab0000000000000000000000007be8076f4ea4a4ad08075c2508e481d6c946d12b00000000000000000000000073a29a1da971497',
  txStatus: 0,
  txParams: ['address', 'amount'],
  txType: CruxWallet.TransactionType.SolanaSPLTokenTransfer,
  createdTime: { msec: 0 },
  submittedTime: { msec: 0 },
  confirmedTime: { msec: 0 },
  dappOriginInfo: mockOriginInfo,
  effectiveRecipient: undefined,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockSOLTXInstructions: SerializableTransactionInfo = {
  chainId: CruxWallet.SOLANA_MAINNET,
  fromAccountId: mockSolanaAccount.accountId,
  id: 'sol-tx',
  txArgs: [],
  txDataUnion: {
    ethTxData1559: undefined,
    ethTxData: undefined,
    solanaTxData: {
      addressTableLookups: [],
      amount: '0',
      feePayer: '6ZpxVa8QbhoLhLUvsXUQJECZ6tRQsc7SUbeVk5HTJQEo',
      feeEstimation: {
        baseFee: BigInt(12),
        computeUnits: 1000000,
        feePerComputeUnit: BigInt(12),
      },
      instructions: [
        {
          programId: 'ComputeBudget111111111111111111111111111111',
          accountMetas: [],
          data: [2, 240, 1, 0, 0],
          decodedData: undefined,
        },
        {
          programId: 'ComputeBudget111111111111111111111111111111',
          accountMetas: [],
          data: [3, 1, 0, 0, 0, 0, 0, 0],
          decodedData: undefined,
        },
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
              isSigner: false,
              isWritable: true,
            },
          ],
          data: [2, 0, 0, 0, 96, 224, 200, 180, 5, 0, 0, 0],
          decodedData: {
            instructionType: 2,
            accountParams: [
              {
                localizedName: 'From account',
                name: 'from_account',
              },
              {
                localizedName: 'To account',
                name: 'to_account',
              },
            ],
            params: [
              {
                name: 'lamports',
                value: '2039280',
                type: 2,
                localizedName: 'lamports',
              },
            ],
          },
        },
      ],
      lamports: '100',
      lastValidBlockHeight: '1',
      messageHeader: {
        numReadonlySignedAccounts: 1,
        numReadonlyUnsignedAccounts: 1,
        numRequiredSignatures: 1,
      },
      recentBlockhash: '1',
      sendOptions: {
        preflightCommitment: '',
        skipPreflight: undefined,
        maxRetries: { maxRetries: 1 },
      },
      signTransactionParam: {
        encodedSerializedMsg: '',
        signatures: [],
      },
      tokenAddress: '',
      staticAccountKeys: [],
      toWalletAddress: mockSolanaAccount.address,
      txType: CruxWallet.TransactionType.SolanaSPLTokenTransfer,
      version: 1,
    },
    filTxData: undefined,
    btcTxData: undefined,
    zecTxData: undefined,
  },
  txHash:
    '0xab834bab0000000000000000000000007be8076f4ea4a4ad08075c2508e481d6c946d12b00000000000000000000000073a29a1da971497',
  txStatus: 0,
  txParams: ['address', 'amount'],
  txType: CruxWallet.TransactionType.SolanaSPLTokenTransfer,
  createdTime: { msec: 0 },
  submittedTime: { msec: 0 },
  confirmedTime: { msec: 0 },
  dappOriginInfo: mockOriginInfo,
  effectiveRecipient: undefined,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockATAInstruction = {
  programId: CruxWallet.SOLANA_ASSOCIATED_TOKEN_PROGRAM_ID,
  accountMetas: [
    {
      pubkey: mockSolanaAccount.address,
      isSigner: true,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
    {
      pubkey: 'ata',
      isSigner: false,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
    {
      pubkey: mockSolanaAccount.address,
      isSigner: true,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
    {
      pubkey: 'mint',
      isSigner: false,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
    {
      pubkey: 'systemProgram',
      isSigner: false,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
    {
      pubkey: 'tokenProgram',
      isSigner: false,
      isWritable: true,
      addrTableLookupIndex: undefined,
    },
  ],
  data: [],
  decodedData: {
    instructionType: 0,
    accountParams: [],
    params: [
      {
        name: 'lamports',
        value: '2039280',
        type: 0,
        localizedName: 'lamports',
      },
    ],
  },
}

export const mockSolanaTransactionInfoAccount: CruxWallet.AccountInfo = {
  ...mockSolanaAccount,
  accountId: mockSolanaTransactionInfo.fromAccountId,
}

export const mockSvmTxInfos: CruxWallet.TransactionInfo[] = [
  deserializeTransaction({
    ...mockSolanaTransactionInfo,
    txStatus: CruxWallet.TransactionStatus.Unapproved,
    txType: CruxWallet.TransactionType.SolanaSystemTransfer,
  }),
  deserializeTransaction({
    ...mockSolanaTransactionInfo,
    txStatus: CruxWallet.TransactionStatus.Unapproved,
    txType: CruxWallet.TransactionType.SolanaSPLTokenTransfer,
  }),
]

export const mockFilSendTransaction: FileCoinTransactionInfo = {
  chainId: CruxWallet.FILECOIN_MAINNET,
  confirmedTime: { msec: Date.now() },
  createdTime: { msec: Date.now() },
  fromAccountId: mockFilecoinAccount.accountId,
  id: 'fil-send-tx',
  dappOriginInfo: undefined,
  submittedTime: { msec: Date.now() },
  txArgs: [],
  txDataUnion: {
    filTxData: {
      to: mockFilecoinAccount.address,
      value: '1000',
      nonce: '1',
      gasFeeCap: '100',
      gasLimit: '200',
      gasPremium: '1',
      maxFee: '1000',
    },
    ethTxData: undefined,
    ethTxData1559: undefined,
    solanaTxData: undefined,
    btcTxData: undefined,
    zecTxData: undefined,
    cardanoTxData: undefined,
    polkadotTxData: undefined,
  },
  txHash: 'fil-send-tx',
  txParams: [],
  txStatus: CruxWallet.TransactionStatus.Confirmed,
  txType: CruxWallet.TransactionType.Other,
  effectiveRecipient: mockAccount.address,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockedErc20ApprovalTransaction = {
  ...mockTransactionInfo,
  txType: CruxWallet.TransactionType.ERC20Approve,
  id: 'erc20-approve-tx',
}

export const mockEthSendTransaction = {
  id: 'eth-send-tx',
  fromAddress: mockAccount.address,
  fromAccountId: mockAccount.accountId,
  txHash: '0xbabaaaaaaaaaaa',
  txDataUnion: {
    ethTxData1559: {
      baseData: {
        chainId: '0xaa36a7',
        nonce: '0xb',
        gasPrice: '0x0',
        gasLimit: '0x5208',
        to: mockEthAccount.accountId.address,
        value: '0x5543df729c0000',
        data: [],
        signOnly: false,
        signedTransaction: 'mockSignedTx',
      },
      maxPriorityFeePerGas: '0x2faf080',
      maxFeePerGas: '0x2faf092',
    },
  },
  txStatus: 4,
  txType: 0,
  txParams: [],
  txArgs: [],
  createdTime: {
    msec: 1697722990427,
  },
  submittedTime: {
    msec: 1697723019222,
  },
  confirmedTime: {
    msec: 1697723040798,
  },
  dappOriginInfo: undefined,
  chainId: CruxWallet.MAINNET_CHAIN_ID,
  effectiveRecipient: mockEthAccount.accountId.address,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockBtcSendTransaction = {
  id: 'btc-send-tx-1',
  fromAddress: mockBtcAccount.address,
  fromAccountId: mockBtcAccount.accountId,
  txHash: 'btc-send-tx',
  txDataUnion: {
    btcTxData: {
      amount: BigInt(10000000000000),
      fee: BigInt(10000000),
      inputs: [
        {
          address: mockBtcAccount.address,
          value: BigInt(10000000000000),
          outpointIndex: 14,
          outpointTxid: 'btc-send-tx',
        },
      ],
      outputs: [
        {
          address: 'another-btc-address',
          value: BigInt(10000000000000),
        },
        {
          address: 'another-btc-address',
          value: BigInt(10000000000000),
        },
      ],
      sendingMaxAmount: false,
      to: 'another-btc-address',
    },
  },
  txStatus: 4,
  txType: CruxWallet.TransactionType.Other,
  txParams: [],
  txArgs: [],
  createdTime: {
    msec: 1697722990427,
  },
  submittedTime: {
    msec: 1697723019222,
  },
  confirmedTime: {
    msec: 1697723040798,
  },
  dappOriginInfo: undefined,
  chainId: CruxWallet.BITCOIN_MAINNET,
  effectiveRecipient: mockBtcAccount.accountId.address,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockZecSendTransaction: SerializableTransactionInfo = {
  id: 'Zec-send-tx-1',
  fromAccountId: mockZecAccount.accountId,
  txHash: 'Zec-send-tx',
  txDataUnion: {
    zecTxData: {
      amount: BigInt(10000000000000),
      fee: BigInt(10000000),
      inputs: [
        {
          address: mockZecAccount.address,
          value: BigInt(10000000000000),
          pool: CruxWallet.ZCashTokenType.kTransparent,
        },
      ],
      outputs: [
        {
          address: 'another-zec-address',
          value: BigInt(10000000000000),
          pool: CruxWallet.ZCashTokenType.kTransparent,
        },
        {
          address: 'another-zec-address',
          value: BigInt(10000000000000),
          pool: CruxWallet.ZCashTokenType.kTransparent,
        },
      ],
      to: 'another-Zec-address',
      zcashTokenType: CruxWallet.ZCashTokenType.kTransparent,
      memo: undefined,
      sendingMaxAmount: false,
    },
  },
  txStatus: 4,
  txType: CruxWallet.TransactionType.Other,
  txParams: [],
  txArgs: [],
  createdTime: {
    msec: 1697722990427,
  },
  submittedTime: {
    msec: 1697723019222,
  },
  confirmedTime: {
    msec: 1697723040798,
  },
  dappOriginInfo: undefined,
  chainId: CruxWallet.Z_CASH_MAINNET,
  effectiveRecipient: mockZecAccount.accountId.address,
  isRetriable: false,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
}

export const mockERC20TransferTransaction: SerializableTransactionInfo = {
  chainId: CruxWallet.MAINNET_CHAIN_ID,
  confirmedTime: { msec: 0 },
  createdTime: { msec: 1755121283613 },
  effectiveRecipient: mockEthAccount.accountId.address,
  fromAccountId: mockEthAccount.accountId,
  id: 'ERC20-transfer-tx-1',
  isRetriable: false,
  dappOriginInfo: mockOriginInfo,
  submittedTime: { msec: 0 },
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
  txArgs: ['0x0d8775f648430679a709e98d2b0cb6250d2887ef', '0x15ddf09c97b0000'],
  txDataUnion: {
    ethTxData1559: {
      maxPriorityFeePerGas: '0x2faf080',
      maxFeePerGas: '0x2faf092',
      baseData: {
        chainId: CruxWallet.MAINNET_CHAIN_ID,
        nonce: '0xb',
        gasPrice: '0x0',
        gasLimit: '0x5208',
        to: mockEthAccount.accountId.address,
        value: '0x5543df729c0000',
        data: [
          168, 0, 5, 168, 0, 5, 168, 0, 5, 168, 0, 5, 168, 0, 5, 168, 0, 5,
        ],
      },
    },
  },
  txHash: 'ERC20-transfer-tx-hash',
  txParams: ['address', 'uint256'],
  txStatus: CruxWallet.TransactionStatus.Unapproved,
  txType: CruxWallet.TransactionType.ERC20Transfer,
}

export const createMockERC20TransferTxArgs = ({
  amount,
  recipient,
}: {
  recipient: string
  amount: number | string
}) => {
  // (address recipient, uint256 amount)
  return [recipient, amount.toString()]
}

export const createMockERC20ApprovalTxArgs = ({
  amount,
  spender,
}: {
  spender: string
  amount: number | string
}) => {
  // (address spender, uint256 amount)
  return [spender, amount.toString()]
}

export const createMockERC721TxArgs = ({
  owner,
  to,
  tokenId,
}: {
  owner: string
  to: string
  tokenId: number | string
}) => {
  // (address owner, address to, uint256 tokenId)
  return [owner, to, tokenId.toString()]
}

export const createMockTransactionInfo = (arg: {
  toAddress: string
  fromAccount: CruxWallet.AccountInfo
  sendApproveOrSellAssetContractAddress: string
  sendApproveOrSellAmount: string
  buyAmount?: string
  buyAssetContractAddress?: string
  isERC20Send?: boolean
  isERC20Approve?: boolean
  isERC721Send?: boolean
  isSwap?: boolean
  coinType: CruxWallet.CoinType
  chainId: string
  tokenId?: string
}): CruxWallet.TransactionInfo => {
  const {
    chainId,
    coinType,
    fromAccount,
    isERC20Send,
    isSwap,
    sendApproveOrSellAmount,
    sendApproveOrSellAssetContractAddress,
    toAddress,
    buyAssetContractAddress,
    isERC20Approve,
    isERC721Send,
    tokenId,
    buyAmount,
  } = arg

  const txBase =
    coinType === CruxWallet.CoinType.FIL
      ? mockFilSendTransaction
      : deserializeTransaction(
          coinType === CruxWallet.CoinType.ETH
            ? mockTransactionInfo
            : coinType === CruxWallet.CoinType.SOL
              ? mockSolanaTransactionInfo
              : mockTransactionInfo,
        )

  const ethTxData = {
    ...txBase.txDataUnion.ethTxData1559,
    maxPriorityFeePerGas: '0x2faf080',
    maxFeePerGas: '0x2faf092',
    baseData: {
      ...txBase.txDataUnion.ethTxData1559?.baseData,
      chainId,
      data: [],
      gasLimit: '1',
      gasPrice: '1',
      nonce: '1',
      signedTransaction: 'signed',
      signOnly: false,
      to: sendApproveOrSellAssetContractAddress,
      value: '1',
    },
  }

  let txArgs: string[] = []
  let swapInfo

  switch (true) {
    case isERC20Approve: {
      txArgs = createMockERC20ApprovalTxArgs({
        amount: sendApproveOrSellAmount,
        spender: fromAccount.address,
      })
    }
    case isERC20Send: {
      txArgs = createMockERC20TransferTxArgs({
        recipient: toAddress,
        amount: sendApproveOrSellAmount,
      })
      txBase.txDataUnion.ethTxData1559 = ethTxData
    }
    case isERC721Send: {
      txArgs = createMockERC721TxArgs({
        owner: fromAccount.address,
        to: toAddress,
        tokenId: tokenId || '',
      })
      txBase.txDataUnion.ethTxData1559 = ethTxData
    }
    case isSwap: {
      swapInfo = {
        sourceCoin: CruxWallet.CoinType.ETH,
        sourceChainId: chainId,
        sourceTokenAddress: sendApproveOrSellAssetContractAddress,
        sourceAmount: sendApproveOrSellAmount,
        destinationCoin: CruxWallet.CoinType.ETH,
        destinationChainId: chainId,
        destinationTokenAddress: buyAssetContractAddress,
        destinationAmount: buyAmount || '',
        destinationAmountMin: '',
        recipient: toAddress,
        provider: CruxWallet.SwapProvider.kLiFi,
      } as CruxWallet.SwapInfo
    }
  }

  if (coinType === CruxWallet.CoinType.SOL) {
    txBase.txDataUnion.solanaTxData = txBase.txDataUnion.solanaTxData!
    txBase.txDataUnion.solanaTxData.tokenAddress =
      sendApproveOrSellAssetContractAddress
  }

  return {
    ...txBase,
    id: `${txBase.id}--${JSON.stringify(arg)}`,
    chainId,
    fromAccountId: fromAccount.accountId,
    txArgs,
    swapInfo,
  }
}

const getMockTransactionType = (
  isSwapOrBridge: boolean,
  transactionType: StorybookTransactionTypes,
  coinType: CruxWallet.CoinType,
) => {
  if (isSwapOrBridge && coinType === CruxWallet.CoinType.SOL) {
    return CruxWallet.TransactionType.SolanaSwap
  }
  if (isSwapOrBridge) {
    return CruxWallet.TransactionType.ETHSwap
  }
  if (transactionType === 'Approve') {
    return CruxWallet.TransactionType.ERC20Approve
  }
  if (coinType === CruxWallet.CoinType.SOL) {
    return CruxWallet.TransactionType.SolanaSystemTransfer
  }
  return CruxWallet.TransactionType.ETHSend
}

export const getPostConfirmationStatusMockTransaction = (
  transactionType: StorybookTransactionTypes,
  transactionStatus: CruxWallet.TransactionStatus,
  transactionCoinType: StorybookCoinTypes,
) => {
  const isSwapOrBridge =
    transactionType === 'Swap' || transactionType === 'Bridge'

  const coin =
    transactionCoinType === 'BTC'
      ? CruxWallet.CoinType.BTC
      : transactionCoinType === 'FIL'
        ? CruxWallet.CoinType.FIL
        : transactionCoinType === 'SOL'
          ? CruxWallet.CoinType.SOL
          : transactionCoinType === 'ZEC'
            ? CruxWallet.CoinType.ZEC
            : CruxWallet.CoinType.ETH

  const chain =
    transactionCoinType === 'BTC'
      ? CruxWallet.BITCOIN_MAINNET
      : transactionCoinType === 'FIL'
        ? CruxWallet.FILECOIN_MAINNET
        : transactionCoinType === 'SOL'
          ? CruxWallet.SOLANA_MAINNET
          : transactionCoinType === 'ZEC'
            ? CruxWallet.Z_CASH_MAINNET
            : CruxWallet.MAINNET_CHAIN_ID

  return {
    ...mockTransactionInfo,
    chainId: chain,
    txArgs: [
      CruxWallet.TransactionType.ERC20Approve
        ? LiFiExchangeProxy
        : '0x0d8775f648430679a709e98d2b0cb6250d2887ef',
      '0x15ddf09c97b0000',
    ],
    txDataUnion: {
      ...mockTransactionInfo.txDataUnion,
      ethTxData1559:
        coin === CruxWallet.CoinType.ETH
          ? {
              ...mockTransactionInfo.txDataUnion.ethTxData1559,
              baseData: {
                ...mockTransactionInfo.txDataUnion.ethTxData1559?.baseData,
                to: mockBasicAttentionToken.contractAddress,
              },
            }
          : undefined,
      solanaTxData:
        coin === CruxWallet.CoinType.SOL
          ? mockSolanaTransactionInfo.txDataUnion.solanaTxData
          : undefined,
    },
    txStatus: transactionStatus,
    txType: getMockTransactionType(isSwapOrBridge, transactionType, coin),
    swapInfoDeprecated: isSwapOrBridge
      ? ({
          fromCoin: CruxWallet.CoinType.ETH,
          fromChainId: CruxWallet.MAINNET_CHAIN_ID,
          fromAsset: mockBasicAttentionToken.contractAddress,
          fromAmount: '9996544123665456564888',
          toCoin: CruxWallet.CoinType.ETH,
          toChainId:
            transactionType === 'Bridge'
              ? CruxWallet.SEPOLIA_CHAIN_ID
              : CruxWallet.MAINNET_CHAIN_ID,
          toAsset: mockUSDCoin.contractAddress,
          toAmount: '111111111111111',
          receiver: '0x0d8775f648430679a709e98d2b0cb6250d2887ef',
          provider: 'lifi',
        } as CruxWallet.SwapInfoDeprecated)
      : undefined,
  } as SerializableTransactionInfo
}

export const mockSuggestedMaxPriorityFeeOptions: MaxPriorityFeeOptionType[] = [
  {
    id: 'slow',
    fee: '0x2171aa3351',
    duration: '28 min',
  },
  {
    id: 'average',
    fee: '0x8171aa3357',
    duration: '7 min',
  },

  {
    id: 'fast',
    fee: '0x1270aa33510',
    duration: '1 min',
  },
]

export const mockParsedERC20ApprovalTransaction: ParsedTransaction =
  parseTransactionWithPrices({
    tx: mockedErc20ApprovalTransaction,
    accounts: {
      ids: [mockEthAccount.accountId.uniqueKey],
      entities: { [mockEthAccount.accountId.uniqueKey]: mockEthAccount },
    },
    gasFee: '100',
    spotPrices: mockSpotPriceRegistry,
    tokensList: mockErc20TokensList,
    transactionAccount: mockAccount,
    transactionNetwork: mockEthMainnet,
  })

export const mockETHSwapTransaction: CruxWallet.TransactionInfo = {
  ...deserializeTransaction(mockTransactionInfo),
  txType: CruxWallet.TransactionType.ETHSwap,
  id: 'mock-eth-swap-tx',
  txStatus: CruxWallet.TransactionStatus.Unapproved,
  swapInfo: {
    routeId: 'test-route-id',
    // Matches the transaction value, as for a native asset swap.
    sourceAmount: '0x15ddf09c97b0000',
    sourceTokenAddress: '',
    sourceCoin: CruxWallet.CoinType.ETH,
    sourceChainId: CruxWallet.MAINNET_CHAIN_ID,
    destinationAmount: '1132328135148601992570',
    destinationTokenAddress: mockBasicAttentionToken.contractAddress,
    destinationCoin: CruxWallet.CoinType.ETH,
    destinationChainId: CruxWallet.MAINNET_CHAIN_ID,
    destinationAmountMin: '',
    recipient: mockAccount.address,
    provider: CruxWallet.SwapProvider.kLiFi,
  },
}

// Token swap that also sends native value, e.g. a bridge fee.
export const mockETHTokenSwapWithNativeValueTransaction: CruxWallet.TransactionInfo =
  {
    ...mockETHSwapTransaction,
    id: 'mock-eth-token-swap-with-native-value-tx',
    swapInfo: {
      ...mockETHSwapTransaction.swapInfo!,
      sourceAmount: '0x56bc75e2d63100000', // 100 BAT
      sourceTokenAddress: mockBasicAttentionToken.contractAddress,
      destinationAmount: '',
      destinationAmountMin: '0x2386f26fc10000',
      destinationTokenAddress: '',
      destinationChainId: CruxWallet.BNB_SMART_CHAIN_MAINNET_CHAIN_ID,
      provider: CruxWallet.SwapProvider.kSquid,
    },
  }

export const mockETHNativeTokenSendTransaction = {
  chainId: CruxWallet.MAINNET_CHAIN_ID,
  confirmedTime: { msec: 0 },
  createdTime: {
    msec: 1697722990427,
  },
  submittedTime: {
    msec: 0,
  },
  effectiveRecipient: mockEthAccount.accountId.address,
  fromAccountId: mockAccount.accountId,
  id: 'eth-native-token-send-tx',
  isRetriable: false,
  dappOriginInfo: undefined,
  swapInfo: undefined,
  swapInfoDeprecated: undefined,
  txArgs: [],
  txHash: '',
  txParams: [],
  txStatus: CruxWallet.TransactionStatus.Unapproved,
  txType: CruxWallet.TransactionType.ETHSend,
  txDataUnion: {
    ethTxData1559: {
      baseData: {
        chainId: '0x1',
        nonce: '',
        gasPrice: '0x5f5e100',
        gasLimit: '0x5208',
        to: mockEthAccount.accountId.address,
        value: '0xad78ebc5ac620000',
        data: [],
        signOnly: false,
        signedTransaction: undefined,
      },
      maxPriorityFeePerGas: '',
      maxFeePerGas: '',
    },
  },
}

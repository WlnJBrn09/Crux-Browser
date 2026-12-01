// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxWallet } from '../constants/types'

// Utils
import { getLocale } from '../../common/locale'
import { getTransactionStatusString } from './tx-utils'

export const errorTxTypes = [
  CruxWallet.TransactionStatus.Error,
  CruxWallet.TransactionStatus.Dropped,
  CruxWallet.TransactionStatus.Rejected,
]

export function getGate3EffectiveStatus(
  swapStatusCode: CruxWallet.Gate3SwapStatusCode,
): { status: CruxWallet.TransactionStatus; label: string } | undefined {
  switch (swapStatusCode) {
    case CruxWallet.Gate3SwapStatusCode.kPending:
      return {
        status: CruxWallet.TransactionStatus.Submitted,
        label: getLocale(S.CRUX_WALLET_SWAP_PENDING),
      }
    case CruxWallet.Gate3SwapStatusCode.kProcessing:
      return {
        status: CruxWallet.TransactionStatus.Submitted,
        label: getLocale(S.CRUX_WALLET_SWAP_PROCESSING),
      }
    case CruxWallet.Gate3SwapStatusCode.kSuccess:
      return {
        status: CruxWallet.TransactionStatus.Confirmed,
        label: getTransactionStatusString(
          CruxWallet.TransactionStatus.Confirmed,
        ),
      }
    case CruxWallet.Gate3SwapStatusCode.kFailed:
      return {
        status: CruxWallet.TransactionStatus.Error,
        label: getTransactionStatusString(CruxWallet.TransactionStatus.Error),
      }
    case CruxWallet.Gate3SwapStatusCode.kRefunded:
      return {
        status: CruxWallet.TransactionStatus.Error,
        label: getLocale(S.CRUX_WALLET_SWAP_REFUNDED),
      }
    default:
      return undefined
  }
}

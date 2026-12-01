// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

// types
import { CruxWallet } from '../../../constants/types'
import { WalletApiEndpointBuilderParams } from '../api-base.slice'

// utils
import { handleEndpointError } from '../../../utils/api-utils'

export const swapEndpoints = ({
  mutation,
  query,
}: WalletApiEndpointBuilderParams) => {
  return {
    generateSwapQuote: mutation<
      {
        response: CruxWallet.SwapQuoteUnion | null
        fees: CruxWallet.SwapFees | null
        error: CruxWallet.SwapErrorUnion | null
        errorString: string
      },
      CruxWallet.SwapQuoteParams
    >({
      queryFn: async (params, { endpoint }, extraOptions, baseQuery) => {
        const { swapService } = baseQuery(undefined).data
        try {
          const result = await swapService.getQuote(params)

          if (result.errorString) {
            console.log(`generateSwapQuote API error: ${result.errorString}`)
          }

          return {
            data: result,
          }
        } catch (error) {
          return handleEndpointError(
            endpoint,
            'Unable to generate Crux Swap quote',
            error,
          )
        }
      },
    }),

    generateSwapTransaction: mutation<
      {
        response: CruxWallet.SwapTransactionUnion | null
        error: CruxWallet.SwapErrorUnion | null
        errorString: string
      },
      CruxWallet.SwapTransactionParamsUnion
    >({
      queryFn: async (params, { endpoint }, extraOptions, baseQuery) => {
        const { swapService } = baseQuery(undefined).data
        try {
          const result = await swapService.getTransaction(params)
          return {
            data: result,
          }
        } catch (error) {
          return handleEndpointError(
            endpoint,
            'Unable to generate Crux Swap transaction',
            error,
          )
        }
      },
    }),

    getSwapStatus: query<
      {
        response: CruxWallet.Gate3SwapStatus | null
        error: CruxWallet.Gate3SwapError | null
        errorString: string
      },
      CruxWallet.Gate3SwapStatusParams | undefined
    >({
      queryFn: async (params, { endpoint }, extraOptions, baseQuery) => {
        if (!params) {
          return {
            data: {
              response: null,
              error: null,
              errorString: '',
            },
          }
        }

        const { swapService } = baseQuery(undefined).data
        try {
          const result = await swapService.getStatus(params)

          if (result.errorString) {
            console.log(`getSwapStatus API error: ${result.errorString}`)
          }

          return {
            data: result,
          }
        } catch (error) {
          return handleEndpointError(
            endpoint,
            'Unable to get swap status',
            error,
          )
        }
      },
    }),
  }
}

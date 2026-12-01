// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at https://mozilla.org/MPL/2.0/.

import { CruxWallet } from '../constants/types'

export class WalletApiProxy {
  walletHandler = new CruxWallet.WalletHandlerRemote()
  jsonRpcService = new CruxWallet.JsonRpcServiceRemote()
  bitcoinWalletService = new CruxWallet.BitcoinWalletServiceRemote()
  polkadotWalletService = new CruxWallet.PolkadotWalletServiceRemote()
  zcashWalletService = new CruxWallet.ZCashWalletServiceRemote()
  cardanoWalletService = new CruxWallet.CardanoWalletServiceRemote()
  swapService = new CruxWallet.SwapServiceRemote()
  simulationService = new CruxWallet.SimulationServiceRemote()
  assetRatioService = new CruxWallet.AssetRatioServiceRemote()
  meldIntegrationService = new CruxWallet.MeldIntegrationServiceRemote()
  keyringService = new CruxWallet.KeyringServiceRemote()
  blockchainRegistry = new CruxWallet.BlockchainRegistryRemote()
  txService = new CruxWallet.TxServiceRemote()
  ethTxManagerProxy = new CruxWallet.EthTxManagerProxyRemote()
  solanaTxManagerProxy = new CruxWallet.SolanaTxManagerProxyRemote()
  filTxManagerProxy = new CruxWallet.FilTxManagerProxyRemote()
  btcTxManagerProxy = new CruxWallet.BtcTxManagerProxyRemote()
  cruxWalletService = new CruxWallet.CruxWalletServiceRemote()
  cruxWalletIpfsService = new CruxWallet.IpfsServiceRemote()

  addJsonRpcServiceObserver(
    observer: CruxWallet.JsonRpcServiceObserverReceiver,
  ) {
    this.jsonRpcService.addObserver(observer.$.bindNewPipeAndPassRemote())
  }

  addKeyringServiceObserver(
    observer: CruxWallet.KeyringServiceObserverReceiver,
  ) {
    this.keyringService.addObserver(observer.$.bindNewPipeAndPassRemote())
  }

  addTxServiceObserver(observer: CruxWallet.TxServiceObserverReceiver) {
    this.txService.addObserver(observer.$.bindNewPipeAndPassRemote())
  }

  addCruxWalletServiceObserver(
    observer: CruxWallet.CruxWalletServiceObserverReceiver,
  ) {
    this.cruxWalletService.addObserver(observer.$.bindNewPipeAndPassRemote())
  }

  addCruxWalletServiceTokenObserver(
    observer: CruxWallet.CruxWalletServiceTokenObserverReceiver,
  ) {
    this.cruxWalletService.addTokenObserver(
      observer.$.bindNewPipeAndPassRemote(),
    )
  }
}

export default WalletApiProxy

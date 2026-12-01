/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_MAX_LOVELACE_SEND_SOLVER_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_MAX_LOVELACE_SEND_SOLVER_H_

#include <string>
#include <vector>

#include "base/types/expected.h"
#include "crux/components/crux_wallet/browser/cardano/cardano_transaction.h"

namespace crux_wallet {

class CardanoMaxLovelaceSendSolver {
 public:
  CardanoMaxLovelaceSendSolver(TxBuilderParms builder_params,
                               std::vector<CardanoTransaction::TxInput> inputs);
  ~CardanoMaxLovelaceSendSolver();

  // Searches for best transaction(lesser fee).
  base::expected<CardanoTransaction, std::string> Solve();

 private:
  FRIEND_TEST_ALL_PREFIXES(CardanoMaxLovelaceSendSolverUnitTest, SetupOutputs);

  // If any of inputs have tokens attached to corresponding utxos make sure
  // there is a valid change output having these tokens set to it.
  static bool SetupOutputs(CardanoTransaction& tx,
                           const TxBuilderParms& builder_params);

  // Various params required to create transaction.
  TxBuilderParms builder_params_;
  // Set of possible inputs to pick for transaction.
  std::vector<CardanoTransaction::TxInput> inputs_;
};

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_CARDANO_CARDANO_MAX_LOVELACE_SEND_SOLVER_H_

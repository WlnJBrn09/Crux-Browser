/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_CASH_DEPOSIT_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_CASH_DEPOSIT_H_

#include <string>

#include "crux/components/crux_ads/core/internal/account/deposits/deposit_interface.h"
#include "crux/components/crux_ads/core/internal/account/deposits/deposits_database_table.h"

namespace crux_ads {

class CashDeposit final : public DepositInterface {
 public:
  // DepositInterface:
  void GetValue(const std::string& creative_instance_id,
                GetDepositCallback callback) override;

 private:
  database::table::Deposits deposits_database_table_;
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_CASH_DEPOSIT_H_

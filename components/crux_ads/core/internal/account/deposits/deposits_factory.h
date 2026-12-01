/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_DEPOSITS_FACTORY_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_DEPOSITS_FACTORY_H_

#include <memory>

#include "crux/components/crux_ads/core/internal/account/deposits/deposit_interface.h"
#include "crux/components/crux_ads/core/mojom/crux_ads.mojom-forward.h"

namespace crux_ads {

class DepositsFactory final {
 public:
  // This class contains only static methods.
  DepositsFactory() = delete;
  DepositsFactory(const DepositsFactory&) = delete;
  DepositsFactory& operator=(const DepositsFactory&) = delete;

  static std::unique_ptr<DepositInterface> Build(
      mojom::ConfirmationType mojom_confirmation_type);
};

}  // namespace crux_ads

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_DEPOSITS_DEPOSITS_FACTORY_H_

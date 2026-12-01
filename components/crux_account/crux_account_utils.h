/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UTILS_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UTILS_H_

#include <cstddef>
#include <string_view>

#include "base/containers/fixed_flat_map.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"

namespace crux_account {

inline constexpr auto kServiceToString =
    base::MakeFixedFlatMap<mojom::Service, std::string_view>({
        {mojom::Service::kAccounts, "accounts"},
        {mojom::Service::kEmailAliases, "email-aliases"},
        {mojom::Service::kPremium, "premium"},
        {mojom::Service::kSync, "sync"},
    });
static_assert(kServiceToString.size() ==
                  static_cast<std::size_t>(mojom::Service::kMaxValue) + 1,
              "kServiceToString must contain all mojom::Service enum values!");

}  // namespace crux_account

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UTILS_H_

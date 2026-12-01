/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_TEST_WALLET_TEST_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_TEST_WALLET_TEST_CONSTANTS_H_

namespace crux_ads::test {

inline constexpr char kWalletPaymentId[] =
    "27a39b2f-9b2e-4eb0-bbb2-2f84447496e7";

inline constexpr char kWalletRecoverySeedBase64[] =
    "x5uBvgI5MTTVY6sjGv65e9EHr8v7i+UxkFB9qVc5fP0=";
inline constexpr char kInvalidWalletRecoverySeed[] =
    "y6vCwhJ6NUUWZ7tkHw76f0FIs9w8j-VylGC0rWd6gQ1=";

inline constexpr char kWalletPublicKey[] =
    "BiG/i3tfNLSeOA9ZF5rkPCGyhkc7KCRbQS3bVGMvFQ0=";

inline constexpr char kWalletSecretKey[] =
    R"(kwUjEEdzI6rkI6hLoyxosa47ZrcZUvbYppAm4zvYF5gGIb+Le180tJ44D1kXmuQ8IbKGRzsoJFtBLdtUYy8VDQ==)";

}  // namespace crux_ads::test

#endif  // CRUX_COMPONENTS_CRUX_ADS_CORE_INTERNAL_ACCOUNT_WALLET_TEST_WALLET_TEST_CONSTANTS_H_

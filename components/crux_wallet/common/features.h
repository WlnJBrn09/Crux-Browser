/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_COMMON_FEATURES_H_
#define CRUX_COMPONENTS_CRUX_WALLET_COMMON_FEATURES_H_

#include "base/feature.h"
#include "base/feature_list.h"
#include "base/metrics/field_trial_params.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "build/build_config.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
namespace crux_wallet::features {

BASE_DECLARE_FEATURE(kCruxWalletBitcoinFeature);
extern const base::FeatureParam<int> kBitcoinRpcThrottle;
extern const base::FeatureParam<bool> kBitcoinTestnetDiscovery;
BASE_DECLARE_FEATURE(kCruxWalletBitcoinImportFeature);
BASE_DECLARE_FEATURE(kCruxWalletBitcoinLedgerFeature);

BASE_DECLARE_FEATURE(kCruxWalletZCashFeature);
// Adds shielded operations support for Z Cash
extern const base::FeatureParam<bool> kZCashShieldedTransactionsEnabled;
// Adds Ironwood transaction support for Z Cash
extern const base::FeatureParam<bool> kZCashIronwoodEnabled;

BASE_DECLARE_FEATURE(kCruxWalletPolkadotFeature);
// Injects `window.injectedWeb3['crux-wallet']` for Polkadot dApps.
extern const base::FeatureParam<bool> kPolkadotDAppSupport;

#if !defined(OFFICIAL_BUILD)
BASE_DECLARE_FEATURE(kCruxWalletDebugFeature);
#endif

BASE_DECLARE_FEATURE(kCruxWalletCardanoFeature);
extern const base::FeatureParam<int> kCardanoRpcThrottle;
extern const base::FeatureParam<bool> kCardanoDAppSupport;

BASE_DECLARE_FEATURE(kCruxWalletAnkrBalancesFeature);
BASE_DECLARE_FEATURE(kCruxWalletTransactionSimulationsFeature);
BASE_DECLARE_FEATURE(kCruxWalletAccountHidingFeature);

#if BUILDFLAG(ENABLE_SNAP)
BASE_DECLARE_FEATURE(kCruxWalletSnapFeature);
#endif

BASE_DECLARE_FEATURE(kCruxWalletSidePanel);

BASE_DECLARE_FEATURE(kCruxWalletMojoForLedgerFeature);

BASE_DECLARE_FEATURE(kCruxWalletFilecoinLedger);

BASE_DECLARE_FEATURE(kCruxWalletCardStackUiFeature);

}  // namespace crux_wallet::features

#endif  // CRUX_COMPONENTS_CRUX_WALLET_COMMON_FEATURES_H_

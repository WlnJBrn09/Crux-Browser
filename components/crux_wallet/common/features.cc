/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/common/features.h"

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "build/build_config.h"

namespace crux_wallet::features {

BASE_FEATURE(kCruxWalletBitcoinFeature,
             "CruxWalletBitcoin",
             base::FEATURE_ENABLED_BY_DEFAULT);
const base::FeatureParam<int> kBitcoinRpcThrottle{&kCruxWalletBitcoinFeature,
                                                  "rpc_throttle", 1};
const base::FeatureParam<bool> kBitcoinTestnetDiscovery{
    &kCruxWalletBitcoinFeature, "testnet_discovery", false};

BASE_FEATURE(kCruxWalletBitcoinImportFeature,
             "CruxWalletBitcoinImport",
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletBitcoinLedgerFeature,
             "CruxWalletBitcoinLedger",
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletZCashFeature,
             "CruxWalletZCash",
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletPolkadotFeature,
             "CruxWalletPolkadot",
#if !BUILDFLAG(IS_ANDROID) && !BUILDFLAG(IS_IOS)
             base::FEATURE_ENABLED_BY_DEFAULT
#else
             base::FEATURE_DISABLED_BY_DEFAULT
#endif
);

const base::FeatureParam<bool> kPolkadotDAppSupport{
    &kCruxWalletPolkadotFeature, "polkadot_dapp_support", false};

#if !defined(OFFICIAL_BUILD)
BASE_FEATURE(kCruxWalletDebugFeature,
             "CruxWalletDebug",
             base::FEATURE_DISABLED_BY_DEFAULT);
#endif

BASE_FEATURE(kCruxWalletCardanoFeature,
             "CruxWalletCardano",
#if !BUILDFLAG(IS_ANDROID)
             base::FEATURE_ENABLED_BY_DEFAULT
#else
             base::FEATURE_DISABLED_BY_DEFAULT

#endif
);
const base::FeatureParam<int> kCardanoRpcThrottle{&kCruxWalletCardanoFeature,
                                                  "rpc_throttle", 1};
const base::FeatureParam<bool> kCardanoDAppSupport{
    &kCruxWalletCardanoFeature, "cardano_dapp_support", true};

const base::FeatureParam<bool> kZCashShieldedTransactionsEnabled{
    &kCruxWalletZCashFeature, "zcash_shielded_transactions_enabled", true};

const base::FeatureParam<bool> kZCashIronwoodEnabled{
    &kCruxWalletZCashFeature, "zcash_ironwood_enabled", true};

BASE_FEATURE(kCruxWalletAnkrBalancesFeature,
             "CruxWalletAnkrBalances",
             base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletTransactionSimulationsFeature,
             "CruxWalletTransactionSimulations",
             base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletMojoForLedgerFeature,
             base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletAccountHidingFeature,
             "CruxWalletAccountHiding",
#if !BUILDFLAG(IS_ANDROID) && !BUILDFLAG(IS_IOS)
             base::FEATURE_ENABLED_BY_DEFAULT
#else
             base::FEATURE_DISABLED_BY_DEFAULT
#endif
);

#if BUILDFLAG(ENABLE_SNAP)
BASE_FEATURE(kCruxWalletSnapFeature, base::FEATURE_DISABLED_BY_DEFAULT);
#endif

BASE_FEATURE(kCruxWalletSidePanel, base::FEATURE_DISABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletFilecoinLedger, base::FEATURE_ENABLED_BY_DEFAULT);

BASE_FEATURE(kCruxWalletCardStackUiFeature, base::FEATURE_DISABLED_BY_DEFAULT);

}  // namespace crux_wallet::features

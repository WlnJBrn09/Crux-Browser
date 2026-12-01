/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/crux_wallet/browser/pref_names.h"

#include <utility>

#include "base/check.h"
#include "base/time/time.h"
#include "base/values.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/browser/json_rpc_service.h"
#include "crux/components/crux_wallet/browser/keyring_service.h"
#include "crux/components/crux_wallet/browser/keyring_service_migrations.h"
#include "crux/components/crux_wallet/common/crux_wallet.mojom.h"
#include "components/pref_registry/pref_registry_syncable.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "components/prefs/scoped_user_pref_update.h"

namespace crux_wallet {

namespace {

constexpr int kDefaultWalletAutoLockMinutes = 10;

// Added 05/2026
inline constexpr char kCruxWalletEip1559ForCustomNetworksMigrated[] =
    "crux.wallet.eip1559_chains_migrated";
// Added 05/2026
inline constexpr char kCruxWalletIsCompressedNftMigrated[] =
    "crux.wallet.is_compressed_nft_migrated";
// Added 05/2026
inline constexpr char kCruxWalletAuroraMainnetMigrated[] =
    "crux.wallet.aurora_mainnet_migrated";
// Added 05/2026
inline constexpr char kCruxWalletIsSPLTokenProgramMigrated[] =
    "crux.wallet.is_spl_token_program_migrated";
// Added 05/2026
inline constexpr char kCruxWalletGoerliNetworkMigrated[] =
    "crux.wallet.custom_networks.goerli_migrated";

// Deprecated 05/2026
inline constexpr char kCruxWalletP3ANewUserBalanceReportedDeprecated[] =
    "crux.wallet.p3a_new_user_balance_reported";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3AActiveWalletDictDeprecated[] =
    "crux.wallet.wallet_p3a_active_wallets";
// Deprecated 05/2026
inline constexpr char kCruxWalletLastTransactionSentTimeDictDeprecated[] =
    "crux.wallet.last_transaction_sent_time_dict";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3ANFTGalleryUsedDeprecated[] =
    "crux.wallet.wallet_p3a_nft_gallery_used";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3AOnboardingLastStepDeprecated[] =
    "crux.wallet.p3a_last_onboarding_step";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3AFirstUnlockTimeDeprecated[] =
    "crux.wallet.p3a_first_unlock_time";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3ALastUnlockTimeDeprecated[] =
    "crux.wallet.p3a_last_unlock_time";
// Deprecated 05/2026
inline constexpr char kCruxWalletP3AUsedSecondDayDeprecated[] =
    "crux.wallet.p3a_used_second_day";

base::DictValue GetDefaultSelectedNetworks() {
  base::DictValue selected_networks;
  selected_networks.Set(kEthereumPrefKey, mojom::kMainnetChainId);
  selected_networks.Set(kSolanaPrefKey, mojom::kSolanaMainnet);
  selected_networks.Set(kFilecoinPrefKey, mojom::kFilecoinMainnet);
  selected_networks.Set(kBitcoinPrefKey, mojom::kBitcoinMainnet);
  selected_networks.Set(kZCashPrefKey, mojom::kZCashMainnet);

  return selected_networks;
}

base::DictValue GetDefaultSelectedNetworksPerOrigin() {
  base::DictValue selected_networks;
  selected_networks.Set(kEthereumPrefKey, base::DictValue());
  selected_networks.Set(kSolanaPrefKey, base::DictValue());
  selected_networks.Set(kFilecoinPrefKey, base::DictValue());
  selected_networks.Set(kBitcoinPrefKey, base::DictValue());
  selected_networks.Set(kZCashPrefKey, base::DictValue());

  return selected_networks;
}

base::DictValue GetDefaultHiddenNetworks() {
  base::DictValue hidden_networks;

  base::ListValue eth_hidden;
  eth_hidden.Append(mojom::kSepoliaChainId);
  eth_hidden.Append(mojom::kFilecoinEthereumTestnetChainId);
  hidden_networks.Set(kEthereumPrefKey, std::move(eth_hidden));

  base::ListValue fil_hidden;
  fil_hidden.Append(mojom::kFilecoinTestnet);
  hidden_networks.Set(kFilecoinPrefKey, std::move(fil_hidden));

  base::ListValue sol_hidden;
  sol_hidden.Append(mojom::kSolanaDevnet);
  sol_hidden.Append(mojom::kSolanaTestnet);
  hidden_networks.Set(kSolanaPrefKey, std::move(sol_hidden));

  base::ListValue btc_hidden;
  btc_hidden.Append(mojom::kBitcoinTestnet);
  hidden_networks.Set(kBitcoinPrefKey, std::move(btc_hidden));

  base::ListValue zec_hidden;
  zec_hidden.Append(mojom::kZCashTestnet);
  hidden_networks.Set(kZCashPrefKey, std::move(zec_hidden));

  base::ListValue cardano_hidden;
  cardano_hidden.Append(mojom::kCardanoTestnet);
  hidden_networks.Set(kCardanoPrefKey, std::move(cardano_hidden));

  base::ListValue polkadot_hidden;
  polkadot_hidden.Append(mojom::kPolkadotTestnet);
  polkadot_hidden.Append(mojom::kPolkadotTestnetAssetHub);
  polkadot_hidden.Append(mojom::kPolkadotPaseoAssetHub);
  hidden_networks.Set(kPolkadotPrefKey, std::move(polkadot_hidden));

  return hidden_networks;
}

}  // namespace

void RegisterLocalStatePrefs(PrefRegistrySimple* registry) {
  registry->RegisterTimePref(kCruxWalletLastUnlockTime, base::Time());
}

void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry) {
  registry->RegisterBooleanPref(kCruxWalletDisabledByPolicy, false);
  registry->RegisterIntegerPref(
      kDefaultEthereumWallet,
      static_cast<int>(
          crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension));
  registry->RegisterIntegerPref(
      kDefaultSolanaWallet,
      static_cast<int>(
          crux_wallet::mojom::DefaultWallet::CruxWalletPreferExtension));
  registry->RegisterIntegerPref(
      kDefaultCardanoWallet,
      static_cast<int>(crux_wallet::mojom::DefaultWallet::CruxWallet));
  registry->RegisterStringPref(kDefaultBaseCurrency, "USD");
  registry->RegisterBooleanPref(kShowWalletIconOnToolbar, true);
  registry->RegisterDictionaryPref(kCruxWalletKeyrings);
  registry->RegisterBooleanPref(kCruxWalletKeyringEncryptionKeysMigrated,
                                false);
  registry->RegisterDictionaryPref(kCruxWalletCustomNetworks);
  registry->RegisterDictionaryPref(kCruxWalletEip1559CustomChains);
  registry->RegisterDictionaryPref(kCruxWalletHiddenNetworks,
                                   GetDefaultHiddenNetworks());
  registry->RegisterListPref(kCruxWalletHiddenAccounts);
  registry->RegisterDictionaryPref(kCruxWalletSelectedNetworks,
                                   GetDefaultSelectedNetworks());
  registry->RegisterDictionaryPref(kCruxWalletSelectedNetworksPerOrigin,
                                   GetDefaultSelectedNetworksPerOrigin());
  registry->RegisterListPref(kCruxWalletUserAssetsList,
                             GetDefaultUserAssets());
  registry->RegisterIntegerPref(kCruxWalletAutoLockMinutes,
                                kDefaultWalletAutoLockMinutes);
  registry->RegisterDictionaryPref(kCruxWalletEthAllowancesCache);
  registry->RegisterDictionaryPref(kCruxWalletPolkadotChainMetadata);
  registry->RegisterTimePref(kCruxWalletLastDiscoveredAssetsAt, base::Time());

  registry->RegisterBooleanPref(kShouldShowWalletSuggestionBadge, true);
  registry->RegisterBooleanPref(kCruxWalletNftDiscoveryEnabled, false);
  registry->RegisterBooleanPref(kCruxWalletPrivateWindowsEnabled, false);

  registry->RegisterStringPref(kCruxWalletSelectedWalletAccount, "");
  registry->RegisterStringPref(kCruxWalletSelectedEthDappAccount, "");
  registry->RegisterStringPref(kCruxWalletSelectedSolDappAccount, "");
  registry->RegisterStringPref(kCruxWalletSelectedAdaDappAccount, "");
  registry->RegisterStringPref(kCruxWalletSelectedDotDappAccount, "");

  registry->RegisterIntegerPref(
      kCruxWalletTransactionSimulationOptInStatus,
      static_cast<int>(crux_wallet::mojom::BlowfishOptInStatus::kUnset));
  registry->RegisterStringPref(kCruxWalletEncryptorSalt, "");
  registry->RegisterDictionaryPref(kCruxWalletMnemonic);
  registry->RegisterBooleanPref(kCruxWalletLegacyEthSeedFormat, false);
  registry->RegisterBooleanPref(kCruxWalletMnemonicBackedUp, false);

  // Register Deprecated CryptoWallet prefs
  // We can eventually remove these. Code removed 05/2025
  registry->RegisterIntegerPref(kERCPrefVersionDeprecated, 0);
  registry->RegisterStringPref(kERCAES256GCMSivNonceDeprecated, "");
  registry->RegisterStringPref(kERCEncryptedSeedDeprecated, "");
  registry->RegisterBooleanPref(kERCOptedIntoCryptoWalletsDeprecated, false);
}

void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry) {
  // Deprecated 05/2026
  registry->RegisterBooleanPref(kCruxWalletP3ANewUserBalanceReportedDeprecated,
                                false);
  // Deprecated 05/2026
  registry->RegisterBooleanPref(kCruxWalletP3ANFTGalleryUsedDeprecated, false);
  // Deprecated 05/2026
  registry->RegisterIntegerPref(kCruxWalletP3AOnboardingLastStepDeprecated, 0);
  // Deprecated 05/2026
  registry->RegisterTimePref(kCruxWalletP3AFirstUnlockTimeDeprecated,
                             base::Time());
  // Deprecated 05/2026
  registry->RegisterTimePref(kCruxWalletP3ALastUnlockTimeDeprecated,
                             base::Time());
  // Deprecated 05/2026
  registry->RegisterBooleanPref(kCruxWalletP3AUsedSecondDayDeprecated, false);
}

void MigrateObsoleteLocalStatePrefs(PrefService* local_state) {
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3ANewUserBalanceReportedDeprecated);
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3ANFTGalleryUsedDeprecated);
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3AOnboardingLastStepDeprecated);
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3AFirstUnlockTimeDeprecated);
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3ALastUnlockTimeDeprecated);
  // Deprecated 05/2026
  local_state->ClearPref(kCruxWalletP3AUsedSecondDayDeprecated);
}

void RegisterProfilePrefsForMigration(
    user_prefs::PrefRegistrySyncable* registry) {
  // Added 05/2026
  registry->RegisterBooleanPref(kCruxWalletEip1559ForCustomNetworksMigrated,
                                false);
  // Added 05/2026
  registry->RegisterBooleanPref(kCruxWalletIsCompressedNftMigrated, false);
  // Added 05/2026
  registry->RegisterBooleanPref(kCruxWalletGoerliNetworkMigrated, false);
  // Added 05/2026
  registry->RegisterBooleanPref(kCruxWalletIsSPLTokenProgramMigrated, false);
  // Added 05/2026
  registry->RegisterBooleanPref(kCruxWalletAuroraMainnetMigrated, false);

  // Added 05/2026
  registry->RegisterDictionaryPref(kCruxWalletP3AActiveWalletDictDeprecated);

  // Added 05/2026
  registry->RegisterDictionaryPref(
      kCruxWalletLastTransactionSentTimeDictDeprecated);

  // Added 08/2026
  registry->RegisterBooleanPref(kCruxWalletLocalhostNetworksMigrated, false);

  // Added 10/2026
  registry->RegisterStringPref(kDefaultBaseCryptocurrencyDeprecated, "");
}

void ClearJsonRpcServiceProfilePrefs(PrefService* prefs) {
  DCHECK(prefs);
  prefs->ClearPref(kCruxWalletCustomNetworks);
  prefs->ClearPref(kCruxWalletHiddenNetworks);
  prefs->ClearPref(kCruxWalletSelectedNetworks);
  prefs->ClearPref(kCruxWalletSelectedNetworksPerOrigin);
  prefs->ClearPref(kCruxWalletEip1559CustomChains);
}

void ClearKeyringServiceProfilePrefs(PrefService* prefs) {
  DCHECK(prefs);
  prefs->ClearPref(kCruxWalletKeyrings);
  prefs->ClearPref(kCruxWalletEncryptorSalt);
  prefs->ClearPref(kCruxWalletMnemonic);
  prefs->ClearPref(kCruxWalletLegacyEthSeedFormat);
  prefs->ClearPref(kCruxWalletMnemonicBackedUp);
  prefs->ClearPref(kCruxWalletAutoLockMinutes);
  prefs->ClearPref(kCruxWalletSelectedWalletAccount);
  prefs->ClearPref(kCruxWalletSelectedEthDappAccount);
  prefs->ClearPref(kCruxWalletSelectedSolDappAccount);
  prefs->ClearPref(kCruxWalletSelectedAdaDappAccount);
  prefs->ClearPref(kCruxWalletSelectedDotDappAccount);
  prefs->ClearPref(kCruxWalletHiddenAccounts);
}

void ClearCruxWalletServicePrefs(PrefService* prefs) {
  DCHECK(prefs);
  prefs->ClearPref(kCruxWalletUserAssetsList);
  prefs->ClearPref(kDefaultBaseCurrency);
  prefs->ClearPref(kCruxWalletEthAllowancesCache);
}

void MigrateCryptoWalletsPrefToCruxWallet(PrefService* prefs) {
  int value = prefs->GetInteger(kDefaultEthereumWallet);
  if (value ==
      static_cast<int>(mojom::DefaultWallet::CryptoWalletsDeprecated)) {
    prefs->SetInteger(
        kDefaultEthereumWallet,
        static_cast<int>(mojom::DefaultWallet::CruxWalletPreferExtension));
  }
}

void MigrateObsoleteProfilePrefs(PrefService* prefs) {
  // Added 07/2023
  MigrateDerivedAccountIndex(prefs);

  // CryptoWallets Removed 05/2025
  MigrateCryptoWalletsPrefToCruxWallet(prefs);

  // Added 05/2026
  prefs->ClearPref(kCruxWalletP3AActiveWalletDictDeprecated);

  // Added 05/2026
  prefs->ClearPref(kCruxWalletLastTransactionSentTimeDictDeprecated);

  // Added 05/2026
  prefs->ClearPref(kCruxWalletEip1559ForCustomNetworksMigrated);
  // Added 05/2026
  prefs->ClearPref(kCruxWalletIsCompressedNftMigrated);
  // Added 05/2026
  prefs->ClearPref(kCruxWalletGoerliNetworkMigrated);
  // Added 05/2026
  prefs->ClearPref(kCruxWalletIsSPLTokenProgramMigrated);
  // Added 05/2026
  prefs->ClearPref(kCruxWalletAuroraMainnetMigrated);

  // Added 08/2026
  CruxWalletService::MaybeMigrateLocalhostNetworks(prefs);

  // Added 10/2026
  prefs->ClearPref(kDefaultBaseCryptocurrencyDeprecated);
}

}  // namespace crux_wallet

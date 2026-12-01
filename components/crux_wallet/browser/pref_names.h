/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_BROWSER_PREF_NAMES_H_
#define CRUX_COMPONENTS_CRUX_WALLET_BROWSER_PREF_NAMES_H_

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));

class PrefService;
class PrefRegistrySimple;

namespace user_prefs {
class PrefRegistrySyncable;
}

namespace crux_wallet {

inline constexpr char kShouldShowWalletSuggestionBadge[] =
    "crux.wallet.should_show_wallet_suggestion_badge";
inline constexpr char kDefaultEthereumWallet[] = "crux.wallet.default_wallet2";
inline constexpr char kDefaultSolanaWallet[] =
    "crux.wallet.default_solana_wallet";
inline constexpr char kDefaultCardanoWallet[] =
    "crux.wallet.default_cardano_wallet";
inline constexpr char kDefaultBaseCurrency[] =
    "crux.wallet.default_base_currency";
inline constexpr char kShowWalletIconOnToolbar[] =
    "crux.wallet.show_wallet_icon_on_toolbar";
inline constexpr char kCruxWalletLastUnlockTime[] =
    "crux.wallet.wallet_last_unlock_time_v2";
inline constexpr char kCruxWalletCustomNetworks[] =
    "crux.wallet.custom_networks";
inline constexpr char kCruxWalletEip1559CustomChains[] =
    "crux.wallet.eip1559_chains";
inline constexpr char kCruxWalletHiddenNetworks[] =
    "crux.wallet.hidden_networks";
inline constexpr char kCruxWalletHiddenAccounts[] =
    "crux.wallet.hidden_accounts";
inline constexpr char kCruxWalletSelectedNetworks[] =
    "crux.wallet.selected_networks";
inline constexpr char kCruxWalletSelectedNetworksPerOrigin[] =
    "crux.wallet.selected_networks_origin";
inline constexpr char kCruxWalletSelectedWalletAccount[] =
    "crux.wallet.selected_wallet_account";
inline constexpr char kCruxWalletSelectedEthDappAccount[] =
    "crux.wallet.selected_eth_dapp_account";
inline constexpr char kCruxWalletSelectedSolDappAccount[] =
    "crux.wallet.selected_sol_dapp_account";
inline constexpr char kCruxWalletSelectedAdaDappAccount[] =
    "crux.wallet.selected_ada_dapp_account";
inline constexpr char kCruxWalletSelectedDotDappAccount[] =
    "crux.wallet.selected_dot_dapp_account";
inline constexpr char kCruxWalletKeyrings[] = "crux.wallet.keyrings";
inline constexpr char kCruxWalletUserAssetsList[] =
    "crux.wallet.wallet_user_assets_list";
inline constexpr char kCruxWalletEthAllowancesCache[] =
    "crux.wallet.eth_allowances_cache";
inline constexpr char kCruxWalletAutoLockMinutes[] =
    "crux.wallet.auto_lock_minutes";
inline constexpr char kCruxWalletKeyringEncryptionKeysMigrated[] =
    "crux.wallet.keyring_encryption_keys_migrated";
inline constexpr char kCruxWalletNftDiscoveryEnabled[] =
    "crux.wallet.nft_discovery_enabled";
inline constexpr char kCruxWalletLastDiscoveredAssetsAt[] =
    "crux.wallet.last_discovered_assets_at";
inline constexpr char kCruxWalletPolkadotChainMetadata[] =
    "crux.wallet.polkadot_chain_metadata";
inline constexpr char kCruxWalletPrivateWindowsEnabled[] =
    "crux.wallet.private_windows_enabled";
inline constexpr char kCruxWalletTransactionSimulationOptInStatus[] =
    "crux.wallet.transaction_simulation_opt_in_status";
inline constexpr char kCruxWalletEncryptorSalt[] =
    "crux.wallet.encryptor_salt";
inline constexpr char kCruxWalletMnemonic[] =
    "crux.wallet.encrypted_mnemonic";
inline constexpr char kCruxWalletLegacyEthSeedFormat[] =
    "crux.wallet.legacy_eth_seed_format";
inline constexpr char kCruxWalletMnemonicBackedUp[] =
    "crux.wallet.mnemonic_backed_up";

// Used to enable/disable Crux Wallet via a policy.
inline constexpr char kCruxWalletDisabledByPolicy[] =
    "crux.wallet.disabled_by_policy";

// Pref keys used within dictionary prefs for per-coin settings.
inline constexpr char kBitcoinPrefKey[] = "bitcoin";
inline constexpr char kZCashPrefKey[] = "zcash";
inline constexpr char kEthereumPrefKey[] = "ethereum";
inline constexpr char kFilecoinPrefKey[] = "filecoin";
inline constexpr char kSolanaPrefKey[] = "solana";
inline constexpr char kCardanoPrefKey[] = "cardano";
inline constexpr char kPolkadotPrefKey[] = "polkadot";

// CryptoWallets prefs
// Deprecated 05/2025
inline constexpr char kERCAES256GCMSivNonceDeprecated[] =
    "crux.wallet.aes_256_gcm_siv_nonce";
inline constexpr char kERCEncryptedSeedDeprecated[] =
    "crux.wallet.encrypted_seed";
inline constexpr char kERCPrefVersionDeprecated[] = "crux.wallet.pref_version";
inline constexpr char kERCOptedIntoCryptoWalletsDeprecated[] =
    "crux.wallet.opted_in";

// Deprecated 12/2025
inline constexpr char kCruxWalletPingReportedUnlockTimeDeprecated[] =
    "crux.wallet.wallet_report_unlock_time_ping";

// Added 08/2026
inline constexpr char kCruxWalletLocalhostNetworksMigrated[] =
    "crux.wallet.localhost_networks_migrated";

// Deprecated 10/2026
inline constexpr char kDefaultBaseCryptocurrencyDeprecated[] =
    "crux.wallet.default_base_cryptocurrency";

// Localstate prefs registration and migration functions.
void RegisterLocalStatePrefs(PrefRegistrySimple* registry);
void RegisterLocalStatePrefsForMigration(PrefRegistrySimple* registry);
void MigrateObsoleteLocalStatePrefs(PrefService* local_state);

// Profile prefs registration and migration functions.
void RegisterProfilePrefs(user_prefs::PrefRegistrySyncable* registry);
void RegisterProfilePrefsForMigration(
    user_prefs::PrefRegistrySyncable* registry);
void ClearJsonRpcServiceProfilePrefs(PrefService* prefs);
void ClearKeyringServiceProfilePrefs(PrefService* prefs);
void ClearCruxWalletServicePrefs(PrefService* prefs);
void MigrateObsoleteProfilePrefs(PrefService* prefs);
void MigrateCryptoWalletsPrefToCruxWallet(PrefService* prefs);

}  // namespace crux_wallet

#endif  // CRUX_COMPONENTS_CRUX_WALLET_BROWSER_PREF_NAMES_H_

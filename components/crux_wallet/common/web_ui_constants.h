
/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_WALLET_COMMON_WEB_UI_CONSTANTS_H_
#define CRUX_COMPONENTS_CRUX_WALLET_COMMON_WEB_UI_CONSTANTS_H_

inline constexpr char kCruxUIWalletURL[] = "chrome://wallet/";
inline constexpr char kCruxUIWalletAccountCreationURL[] =
    "crux://wallet/crypto/accounts/add-account/create/";
inline constexpr char kCruxUIWalletPanelURL[] =
    "chrome://wallet-panel.top-chrome/";
// Same host as the bubble; ?isSidePanel=true is the sole isSidePanel signal.
inline constexpr char kCruxUIWalletSidePanelURL[] =
    "chrome://wallet-panel.top-chrome/?isSidePanel=true";
inline constexpr char kWalletPanelHost[] = "wallet-panel.top-chrome";
inline constexpr char kCruxUIWalletPageURL[] = "chrome://wallet/";
inline constexpr char kWalletPageHost[] = "wallet";
inline constexpr char kWalletSettingsURL[] = "crux://settings/wallet";
inline constexpr char kUntrustedLedgerHost[] = "ledger-bridge";
inline constexpr char kUntrustedLedgerURL[] =
    "chrome-untrusted://ledger-bridge/";
inline constexpr char kUntrustedNftHost[] = "nft-display";
inline constexpr char kUntrustedNftURL[] = "chrome-untrusted://nft-display/";
inline constexpr char kUntrustedLineChartHost[] = "line-chart-display";
inline constexpr char kUntrustedLineChartURL[] =
    "chrome-untrusted://line-chart-display/";
inline constexpr char kUntrustedMarketHost[] = "market-display";
inline constexpr char kUntrustedMarketURL[] =
    "chrome-untrusted://market-display/";
inline constexpr char kUntrustedTrezorHost[] = "trezor-bridge";
inline constexpr char kUntrustedTrezorURL[] =
    "chrome-untrusted://trezor-bridge/";
inline constexpr char kTrezorConnectHost[] = "connect.trezor.io";
inline constexpr char kTrezorConnectURL[] = "https://connect.trezor.io/";
inline constexpr char kUntrustedPolkadotHost[] = "polkadot-bridge";
inline constexpr char kUntrustedPolkadotURL[] =
    "chrome-untrusted://polkadot-bridge/";
inline constexpr char kUntrustedSnapHost[] = "snap-host";
inline constexpr char kUntrustedSnapURL[] = "chrome-untrusted://snap-host/";
inline constexpr char kSnapsContainerHost[] = "snaps-container";
inline constexpr char kCruxUISnapsContainerURL[] = "chrome://snaps-container/";

#endif  // CRUX_COMPONENTS_CRUX_WALLET_COMMON_WEB_UI_CONSTANTS_H_

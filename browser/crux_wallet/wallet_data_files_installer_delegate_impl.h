/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_WALLET_WALLET_DATA_FILES_INSTALLER_DELEGATE_IMPL_H_
#define CRUX_BROWSER_CRUX_WALLET_WALLET_DATA_FILES_INSTALLER_DELEGATE_IMPL_H_

#include "crux/components/crux_wallet/browser/wallet_data_files_installer_delegate.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

static_assert(BUILDFLAG(ENABLE_CRUX_WALLET));
namespace crux_wallet {

class WalletDataFilesInstallerDelegateImpl
    : public WalletDataFilesInstallerDelegate {
 public:
  WalletDataFilesInstallerDelegateImpl() = default;
  ~WalletDataFilesInstallerDelegateImpl() override = default;
  component_updater::ComponentUpdateService* GetComponentUpdater() override;
};

}  // namespace crux_wallet

#endif  // CRUX_BROWSER_CRUX_WALLET_WALLET_DATA_FILES_INSTALLER_DELEGATE_IMPL_H_

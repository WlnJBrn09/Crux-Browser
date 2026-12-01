/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/crux_wallet_service_delegate_base.h"

#include "base/auto_reset.h"
#include "base/command_line.h"
#include "crux/components/crux_wallet/browser/crux_wallet_constants.h"
#include "crux/components/crux_wallet/browser/permission_utils.h"
#include "crux/components/permissions/contexts/crux_wallet_permission_context.h"
#include "chrome/browser/profiles/profile.h"
#include "components/permissions/permission_util.h"
#include "content/public/browser/browser_context.h"

namespace {
bool g_enable_wallet_autolock = true;
}

namespace crux_wallet {

CruxWalletServiceDelegateBase::CruxWalletServiceDelegateBase(
    content::BrowserContext* context)
    : context_(context) {
  wallet_base_directory_ = context->GetPath().AppendASCII(kWalletBaseDirectory);
  is_private_window_ =
      Profile::FromBrowserContext(context)->IsIncognitoProfile();
}

CruxWalletServiceDelegateBase::~CruxWalletServiceDelegateBase() = default;

bool CruxWalletServiceDelegateBase::HasPermission(mojom::CoinType coin,
                                                   const url::Origin& origin,
                                                   const std::string& account) {
  bool has_permission = false;
  auto type = CoinTypeToPermissionType(coin);
  if (!type) {
    return false;
  }

  bool success = permissions::CruxWalletPermissionContext::HasPermission(
      *type, context_, origin, account, &has_permission);
  return success && has_permission;
}

bool CruxWalletServiceDelegateBase::ResetPermission(
    mojom::CoinType coin,
    const url::Origin& origin,
    const std::string& account) {
  auto type = CoinTypeToPermissionType(coin);
  if (!type) {
    return false;
  }

  return permissions::CruxWalletPermissionContext::ResetPermission(
      *type, context_, origin, account);
}

void CruxWalletServiceDelegateBase::ResetPermissionsForAccount(
    mojom::CoinType coin,
    const std::string& account) {
  auto type = CoinTypeToPermissionType(coin);
  if (!type) {
    return;
  }

  const auto content_settings_type =
      permissions::PermissionUtil::PermissionTypeToContentSettingsTypeSafe(
          *type);
  permissions::CruxWalletPermissionContext::ResetPermissionsForAccount(
      context_, content_settings_type, account);
}

bool CruxWalletServiceDelegateBase::IsPermissionDenied(
    mojom::CoinType coin,
    const url::Origin& origin) {
  auto type = CoinTypeToPermissionType(coin);
  if (!type) {
    return false;
  }

  return permissions::CruxWalletPermissionContext::IsPermissionDenied(
      *type, context_, origin);
}

void CruxWalletServiceDelegateBase::ResetAllPermissions() {
  permissions::CruxWalletPermissionContext::ResetAllPermissions(context_);
}

base::FilePath CruxWalletServiceDelegateBase::GetWalletBaseDirectory() {
  return wallet_base_directory_;
}

bool CruxWalletServiceDelegateBase::IsPrivateWindow() {
  return is_private_window_;
}

bool CruxWalletServiceDelegateBase::IsAutolockEnabled() {
  return g_enable_wallet_autolock;
}

// static
base::AutoReset<bool>
CruxWalletServiceDelegateBase::GetScopedDisableAutolockForTesting() {
  return {&g_enable_wallet_autolock, false};
}

}  // namespace crux_wallet

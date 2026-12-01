/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/crux_wallet_provider_delegate_impl.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/functional/bind.h"
#include "base/strings/string_util.h"
#include "crux/browser/crux_wallet/crux_wallet_provider_delegate_impl_helper.h"
#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"
#include "crux/components/crux_wallet/browser/permission_utils.h"
#include "crux/components/permissions/contexts/crux_wallet_permission_context.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/visibility.h"
#include "content/public/browser/web_contents.h"

namespace crux_wallet {

namespace {

bool IsAccountInAllowedList(const std::vector<std::string>& allowed_accounts,
                            const std::string& account) {
  for (const auto& allowed_account : allowed_accounts) {
    if (base::CompareCaseInsensitiveASCII(account, allowed_account) == 0) {
      return true;
    }
  }
  return false;
}

void OnRequestPermissions(
    CruxWalletProviderDelegate::RequestPermissionsCallback callback,
    std::vector<std::string> allowed_addresses) {
  std::move(callback).Run(mojom::RequestPermissionsError::kNone,
                          std::move(allowed_addresses));
}

}  // namespace

CruxWalletProviderDelegateImpl::CruxWalletProviderDelegateImpl(
    content::WebContents* web_contents,
    content::GlobalRenderFrameHostId render_frame_host_id)
    : WebContentsObserver(web_contents), host_id_(render_frame_host_id) {}

CruxWalletProviderDelegateImpl::~CruxWalletProviderDelegateImpl() = default;

bool CruxWalletProviderDelegateImpl::IsTabVisible() {
  CHECK(web_contents());
  return web_contents()->GetVisibility() == content::Visibility::VISIBLE;
}

void CruxWalletProviderDelegateImpl::ShowPanel(const url::Origin& origin) {
  ::crux_wallet::ShowPanel(web_contents());
}

void CruxWalletProviderDelegateImpl::ShowWalletBackup() {
  ::crux_wallet::ShowWalletBackup();
}

void CruxWalletProviderDelegateImpl::UnlockWallet() {
  ::crux_wallet::UnlockWallet();
}

void CruxWalletProviderDelegateImpl::WalletInteractionDetected() {
  ::crux_wallet::WalletInteractionDetected(web_contents());
}

void CruxWalletProviderDelegateImpl::ShowAccountCreation(
    mojom::CoinType type,
    const url::Origin& origin) {
  DCHECK(type == mojom::CoinType::SOL || type == mojom::CoinType::ADA ||
         type == mojom::CoinType::DOT);
  ::crux_wallet::ShowAccountCreation(web_contents(), type);
}

std::optional<std::vector<std::string>>
CruxWalletProviderDelegateImpl::GetAllowedAccounts(
    mojom::CoinType type,
    const std::vector<std::string>& accounts) {
  if (IsPermissionDenied(type)) {
    return std::vector<std::string>();
  }

  auto permission = CoinTypeToPermissionType(type);
  if (!permission) {
    return std::nullopt;
  }

  return permissions::CruxWalletPermissionContext::GetAllowedAccounts(
      *permission, content::RenderFrameHost::FromID(host_id_), accounts);
}

void CruxWalletProviderDelegateImpl::RequestPermissions(
    mojom::CoinType type,
    const std::vector<std::string>& accounts,
    const url::Origin& origin,
    RequestPermissionsCallback callback) {
  if (!IsWeb3NotificationAllowed()) {
    std::move(callback).Run(mojom::RequestPermissionsError::kNone,
                            std::vector<std::string>());
    return;
  }
  auto request_type = CoinTypeToPermissionRequestType(type);
  auto permission = CoinTypeToPermissionType(type);
  if (!request_type || !permission) {
    std::move(callback).Run(mojom::RequestPermissionsError::kInternal,
                            std::nullopt);
    return;
  }
  // Check if there's already a permission request in progress
  auto* rfh = content::RenderFrameHost::FromID(host_id_);
  if (rfh && permissions::CruxWalletPermissionContext::HasRequestsInProgress(
                 rfh, *request_type)) {
    std::move(callback).Run(mojom::RequestPermissionsError::kRequestInProgress,
                            std::nullopt);
    return;
  }

  permissions::CruxWalletPermissionContext::RequestWalletPermissions(
      accounts, *permission, origin, content::RenderFrameHost::FromID(host_id_),
      base::BindOnce(&OnRequestPermissions, std::move(callback)));
}

bool CruxWalletProviderDelegateImpl::IsAccountAllowed(
    mojom::CoinType type,
    const std::string& account) {
  auto permission = CoinTypeToPermissionType(type);
  if (!permission) {
    return false;
  }

  const auto allowed_accounts =
      permissions::CruxWalletPermissionContext::GetAllowedAccounts(
          *permission, content::RenderFrameHost::FromID(host_id_), {account});

  return allowed_accounts && IsAccountInAllowedList(*allowed_accounts, account);
}

bool CruxWalletProviderDelegateImpl::IsPermissionDenied(mojom::CoinType type) {
  auto permission = CoinTypeToPermissionType(type);
  if (!permission) {
    return false;
  }

  auto* rfh = content::RenderFrameHost::FromID(host_id_);
  if (!rfh) {
    return false;
  }

  auto* web_contents = content::WebContents::FromRenderFrameHost(rfh);

  return permissions::CruxWalletPermissionContext::IsPermissionDenied(
      *permission, web_contents->GetBrowserContext(),
      url::Origin::Create(rfh->GetLastCommittedURL()));
}

}  // namespace crux_wallet

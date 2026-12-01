/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"

#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "crux/browser/crux_wallet/crux_wallet_provider_delegate_impl.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/cardano/cardano_provider_impl.h"
#include "crux/components/crux_wallet/browser/ethereum_provider_impl.h"
#include "crux/components/crux_wallet/browser/permission_utils.h"
#include "crux/components/crux_wallet/browser/polkadot/polkadot_provider_impl.h"
#include "crux/components/crux_wallet/browser/solana_provider_impl.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "components/permissions/permission_request.h"
#include "components/permissions/permission_request_manager.h"
#include "components/permissions/request_type.h"
#include "components/tabs/public/tab_interface.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/global_routing_id.h"
#include "content/public/browser/web_contents.h"
#include "url/gurl.h"

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/ui/crux_wallet/wallet_bubble_manager_delegate.h"
#endif

namespace crux_wallet {

namespace {

std::unique_ptr<CruxWalletProviderDelegate> CreateDelegate(
    content::WebContents* web_contents,
    content::GlobalRenderFrameHostId host_id) {
  return std::make_unique<CruxWalletProviderDelegateImpl>(web_contents,
                                                           host_id);
}

}  // namespace

DEFINE_USER_DATA(CruxWalletTabHelper);

// static
CruxWalletTabHelper* CruxWalletTabHelper::From(tabs::TabInterface* tab) {
  return tab ? Get(tab->GetUnownedUserDataHost()) : nullptr;
}

CruxWalletTabHelper::CruxWalletTabHelper(tabs::TabInterface& tab)
    : tabs::ContentsObservingTabFeature(tab),
      scoped_unowned_user_data_(tab.GetUnownedUserDataHost(), *this) {}

CruxWalletTabHelper::~CruxWalletTabHelper() {
#if !BUILDFLAG(IS_ANDROID)
  if (IsShowingBubble()) {
    CloseBubble();
  }
#endif  // !BUILDFLAG(IS_ANDROID)
}

// static
void CruxWalletTabHelper::BindEthereumProvider(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<mojom::EthereumProvider> receiver) {
  auto* crux_wallet_service = CruxWalletServiceFactory::GetServiceForContext(
      frame_host->GetBrowserContext());
  if (!crux_wallet_service) {
    return;
  }
  auto* host_content_settings_map =
      HostContentSettingsMapFactory::GetForProfile(
          frame_host->GetBrowserContext());
  if (!host_content_settings_map) {
    return;
  }

  content::WebContents* web_contents =
      content::WebContents::FromRenderFrameHost(frame_host);

  auto* prefs = user_prefs::UserPrefs::Get(web_contents->GetBrowserContext());
  if (!prefs) {
    return;
  }

  auto* tab_helper = CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(web_contents));
  if (!tab_helper) {
    return;
  }
  url::Origin origin = frame_host->GetLastCommittedOrigin();
  if (!IsValidDappOrigin(origin)) {
    return;
  }

  tab_helper->ethereum_provider_receivers_.Add(
      std::make_unique<EthereumProviderImpl>(
          host_content_settings_map, crux_wallet_service,
          std::make_unique<CruxWalletProviderDelegateImpl>(
              web_contents, frame_host->GetGlobalId()),
          prefs, origin),
      std::move(receiver));
}

// static
void CruxWalletTabHelper::BindSolanaProvider(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<mojom::SolanaProvider> receiver) {
  auto* crux_wallet_service = CruxWalletServiceFactory::GetServiceForContext(
      frame_host->GetBrowserContext());
  if (!crux_wallet_service) {
    return;
  }
  auto* host_content_settings_map =
      HostContentSettingsMapFactory::GetForProfile(
          frame_host->GetBrowserContext());
  if (!host_content_settings_map) {
    return;
  }
  content::WebContents* web_contents =
      content::WebContents::FromRenderFrameHost(frame_host);

  auto* tab_helper = CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(web_contents));
  if (!tab_helper) {
    return;
  }

  url::Origin origin = frame_host->GetLastCommittedOrigin();
  if (!IsValidDappOrigin(origin)) {
    return;
  }

  tab_helper->solana_provider_receivers_.Add(
      std::make_unique<SolanaProviderImpl>(
          *host_content_settings_map, crux_wallet_service,
          std::make_unique<CruxWalletProviderDelegateImpl>(
              web_contents, frame_host->GetGlobalId()),
          origin),
      std::move(receiver));
}

// static
void CruxWalletTabHelper::BindCardanoProvider(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<mojom::CardanoProvider> receiver) {
  if (!IsCardanoDAppSupportEnabled()) {
    return;
  }
  auto* crux_wallet_service = CruxWalletServiceFactory::GetServiceForContext(
      frame_host->GetBrowserContext());
  if (!crux_wallet_service) {
    return;
  }
  auto* host_content_settings_map =
      HostContentSettingsMapFactory::GetForProfile(
          frame_host->GetBrowserContext());
  if (!host_content_settings_map) {
    return;
  }
  content::WebContents* web_contents =
      content::WebContents::FromRenderFrameHost(frame_host);

  auto* tab_helper = CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(web_contents));
  if (!tab_helper) {
    return;
  }

  url::Origin origin = frame_host->GetLastCommittedOrigin();
  if (!IsValidDappOrigin(origin)) {
    return;
  }

  tab_helper->cardano_provider_receivers_.Add(
      std::make_unique<CardanoProviderImpl>(
          *crux_wallet_service,
          base::BindRepeating(&CreateDelegate, web_contents,
                              frame_host->GetGlobalId()),
          origin),
      std::move(receiver));
}

// static
void CruxWalletTabHelper::BindPolkadotProvider(
    content::RenderFrameHost* const frame_host,
    mojo::PendingReceiver<mojom::PolkadotProvider> receiver) {
  if (!IsPolkadotDAppSupportEnabled()) {
    return;
  }
  auto* crux_wallet_service = CruxWalletServiceFactory::GetServiceForContext(
      frame_host->GetBrowserContext());
  if (!crux_wallet_service) {
    return;
  }
  content::WebContents* web_contents =
      content::WebContents::FromRenderFrameHost(frame_host);

  auto* tab_helper = CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(web_contents));
  if (!tab_helper) {
    return;
  }

  url::Origin origin = frame_host->GetLastCommittedOrigin();
  if (!IsValidDappOrigin(origin)) {
    return;
  }

  tab_helper->polkadot_provider_receivers_.Add(
      std::make_unique<PolkadotProviderImpl>(
          *crux_wallet_service->keyring_service(),
          *crux_wallet_service->GetPolkadotWalletService(),
          base::BindRepeating(&CreateDelegate, web_contents,
                              frame_host->GetGlobalId()),
          origin),
      std::move(receiver));
}

void CruxWalletTabHelper::OnDiscardContents(
    tabs::TabInterface* tab,
    content::WebContents* old_contents,
    content::WebContents* new_contents) {
  // The providers, connections and bubble belong to the old contents' frames.
#if !BUILDFLAG(IS_ANDROID)
  if (IsShowingBubble()) {
    CloseBubble();
  }
  wallet_bubble_manager_delegate_.reset();
#endif  // !BUILDFLAG(IS_ANDROID)
  ethereum_provider_receivers_.Clear();
  solana_provider_receivers_.Clear();
  cardano_provider_receivers_.Clear();
  polkadot_provider_receivers_.Clear();
  tabs::ContentsObservingTabFeature::OnDiscardContents(tab, old_contents,
                                                       new_contents);
}

#if !BUILDFLAG(IS_ANDROID)
void CruxWalletTabHelper::ShowBubbleImpl(GURL url) {
  // Dapp requests always use the bubble for this PoC. Contextual side panel
  // hosting is limited to the base wallet panel URL (no in-panel navigation).
  wallet_bubble_manager_delegate_ =
      WalletBubbleManagerDelegate::MaybeCreate(web_contents(), url);
  if (!wallet_bubble_manager_delegate_) {
    return;
  }
  if (!tab().IsActivated()) {
    return;
  }
  wallet_bubble_manager_delegate_->ShowBubble();
  if (show_bubble_callback_for_testing_) {
    std::move(show_bubble_callback_for_testing_).Run();
  }
}

void CruxWalletTabHelper::ShowBubble() {
  if (skip_delegate_for_testing_) {
    is_showing_bubble_for_testing_ = true;
    return;
  }
  auto bubble_url = GetBubbleURL();
  if (!bubble_url.is_valid()) {
    return;
  }

  ShowBubbleImpl(bubble_url);
}

void CruxWalletTabHelper::ShowApproveWalletBubble() {
  // If the Wallet page is open, then it will try to open the UI.
  // But the user may have already had the panel UI opened.
  // We want to avoid a hiding / showing of the panel in that case.
  if (IsShowingBubble()) {
    return;
  }

  ShowBubbleImpl(GetApproveBubbleURL());
}

void CruxWalletTabHelper::CloseBubble() {
  if (skip_delegate_for_testing_) {
    is_showing_bubble_for_testing_ = false;
    return;
  }
  if (wallet_bubble_manager_delegate_) {
    wallet_bubble_manager_delegate_->CloseBubble();
  }
}

bool CruxWalletTabHelper::IsShowingBubble() {
  if (skip_delegate_for_testing_) {
    return is_showing_bubble_for_testing_;
  }
  return wallet_bubble_manager_delegate_ &&
         wallet_bubble_manager_delegate_->IsShowingBubble();
}

bool CruxWalletTabHelper::IsBubbleClosedForTesting() {
  return wallet_bubble_manager_delegate_ &&
         wallet_bubble_manager_delegate_->IsBubbleClosedForTesting();
}

GURL CruxWalletTabHelper::GetBubbleURL() {
  auto* manager =
      permissions::PermissionRequestManager::FromWebContents(web_contents());
  if (!manager) {
    return GURL();
  }

  GURL webui_url = GURL(kCruxUIWalletPanelURL);

  // General panel UI if no pending ethereum permission request.
  // Only check the first entry because it will not be grouped with other
  // types.
  if (manager->Requests().empty() ||
      (manager->Requests()[0]->request_type() !=
           permissions::RequestType::kCruxEthereum &&
       manager->Requests()[0]->request_type() !=
           permissions::RequestType::kCruxSolana &&
       manager->Requests()[0]->request_type() !=
           permissions::RequestType::kCruxCardano &&
       manager->Requests()[0]->request_type() !=
           permissions::RequestType::kCruxPolkadot)) {
    return webui_url;
  }

  // Handle ConnectWithSite (ethereum permission) request.
  std::vector<std::string> accounts;
  url::Origin requesting_origin;
  for (const auto& request : manager->Requests()) {
    std::string account;
    if (!ParseRequestingOriginFromSubRequest(
            request->request_type(),
            url::Origin::Create(request->requesting_origin()),
            &requesting_origin, &account)) {
      continue;
    }
    accounts.push_back(account);
  }
  DCHECK(!accounts.empty());

  webui_url =
      GetConnectWithSiteWebUIURL(webui_url, accounts, requesting_origin);
  DCHECK(webui_url.is_valid());

  return webui_url;
}

content::WebContents* CruxWalletTabHelper::GetBubbleWebContentsForTesting() {
  return wallet_bubble_manager_delegate_->GetWebContentsForTesting();
}

views::Widget* CruxWalletTabHelper::GetBubbleWidgetForTesting() {
  return wallet_bubble_manager_delegate_
      ->GetBubbleWidgetForTesting();  // IN-TEST
}

GURL CruxWalletTabHelper::GetApproveBubbleURL() {
  GURL webui_url = GURL(kCruxUIWalletPanelURL);
  GURL::Replacements replacements;
  const std::string ref = "approveTransaction";
  replacements.SetRefStr(ref);
  return webui_url.ReplaceComponents(replacements);
}

#endif  // !BUILDFLAG(IS_ANDROID)

}  // namespace crux_wallet

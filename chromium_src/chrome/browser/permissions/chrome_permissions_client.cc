/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/permissions/chrome_permissions_client.h"

#define MaybeCreateMessageUI MaybeCreateMessageUI_ChromiumImpl
#include <chrome/browser/permissions/chrome_permissions_client.cc>
#undef MaybeCreateMessageUI

#include <vector>

#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "build/build_config.h"
#include "components/permissions/permission_request.h"
#include "components/permissions/request_type.h"
#include "url/origin.h"

#if BUILDFLAG(IS_ANDROID) && BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/permissions/crux_wallet_permission_prompt_android.h"
#include "components/permissions/android/permission_prompt/permission_prompt_android.h"
#endif

bool ChromePermissionsClient::CruxCanBypassEmbeddingOriginCheck(
    ContentSettingsType type,
    const GURL& requesting_origin,
    const GURL& embedding_origin) {
  // Note that requesting_origin has an address in it at this point.
  // But even if we get the original origin without the address, we can't
  // check it against the embedding origin for CRUX_ETHEREUM and CRUX_SOLANA
  // here because it can be allowed across origins via the iframe `allow`
  // attribute with the `ethereum` and `solana` feature policy.
  // Without this check we'd fail Chromium's origin check.
  // We instead handle this in crux_wallet_render_frame_observer.cc by not
  // exposing the API which can request permission when the origin is 3p and
  // the feature policy is not allowed explicitly. We ensure that the correct
  // handling is covered via the browser tests:
  // SolanaProviderRendererTest.Iframe3P and
  // JSEthereumProviderBrowserTest.Iframe3P
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (type == ContentSettingsType::CRUX_ETHEREUM ||
      type == ContentSettingsType::CRUX_SOLANA ||
      type == ContentSettingsType::CRUX_CARDANO ||
      type == ContentSettingsType::CRUX_POLKADOT) {
    return true;
  }
#endif

  return CanBypassEmbeddingOriginCheck(requesting_origin, embedding_origin);
}

#if BUILDFLAG(IS_ANDROID)
std::unique_ptr<ChromePermissionsClient::PermissionMessageDelegate>
ChromePermissionsClient::MaybeCreateMessageUI(
    content::WebContents* web_contents,
    const permissions::PermissionRequest& request,
    base::WeakPtr<permissions::PermissionPromptAndroid> prompt) {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  const auto& requests = prompt->delegate_public()->Requests();
  if (requests.size() > 0) {
    crux_wallet::mojom::CoinType coin_type =
        crux_wallet::mojom::CoinType::ETH;
    permissions::RequestType request_type = requests[0]->request_type();
    if (request_type == permissions::RequestType::kCruxEthereum ||
        request_type == permissions::RequestType::kCruxSolana ||
        request_type == permissions::RequestType::kCruxCardano ||
        request_type == permissions::RequestType::kCruxPolkadot) {
      if (request_type == permissions::RequestType::kCruxSolana) {
        coin_type = crux_wallet::mojom::CoinType::SOL;
      }
      if (request_type == permissions::RequestType::kCruxCardano) {
        coin_type = crux_wallet::mojom::CoinType::ADA;
      }
      if (request_type == permissions::RequestType::kCruxPolkadot) {
        coin_type = crux_wallet::mojom::CoinType::DOT;
      }
      auto delegate = std::make_unique<CruxWalletPermissionPrompt::Delegate>(
          std::move(prompt));
      return std::make_unique<CruxWalletPermissionPrompt>(
          web_contents, std::move(delegate), coin_type, *requests[0]);
    }
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  return MaybeCreateMessageUI_ChromiumImpl(web_contents, request,
                                           std::move(prompt));
}
#endif  // BUILDFLAG(IS_ANDROID)

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/permissions/permission_manager_factory.h"

#include "crux/browser/geolocation/crux_geolocation_permission_context_delegate.h"
#include "crux/browser/permissions/permission_lifetime_manager_factory.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/permissions/contexts/crux_google_sign_in_permission_context.h"
#include "crux/components/permissions/contexts/crux_open_ai_chat_permission_context.h"
#include "crux/components/permissions/permission_lifetime_manager.h"
#include "components/permissions/features.h"
#include "components/permissions/permission_manager.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/permissions/contexts/crux_wallet_permission_context.h"
#endif

#define GeolocationPermissionContextDelegate \
  CruxGeolocationPermissionContextDelegate

#define BuildServiceInstanceForBrowserContext \
  BuildServiceInstanceForBrowserContext_ChromiumImpl

#include <chrome/browser/permissions/permission_manager_factory.cc>

#undef GeolocationPermissionContextDelegate
#undef BuildServiceInstanceForBrowserContext

std::unique_ptr<KeyedService>
PermissionManagerFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  Profile* profile = Profile::FromBrowserContext(context);
  auto permission_contexts = CreatePermissionContexts(profile);

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  permission_contexts[ContentSettingsType::CRUX_ETHEREUM] =
      std::make_unique<permissions::CruxWalletPermissionContext>(
          profile, ContentSettingsType::CRUX_ETHEREUM);
  permission_contexts[ContentSettingsType::CRUX_SOLANA] =
      std::make_unique<permissions::CruxWalletPermissionContext>(
          profile, ContentSettingsType::CRUX_SOLANA);
  permission_contexts[ContentSettingsType::CRUX_CARDANO] =
      std::make_unique<permissions::CruxWalletPermissionContext>(
          profile, ContentSettingsType::CRUX_CARDANO);
  permission_contexts[ContentSettingsType::CRUX_POLKADOT] =
      std::make_unique<permissions::CruxWalletPermissionContext>(
          profile, ContentSettingsType::CRUX_POLKADOT);
#endif
  permission_contexts[ContentSettingsType::CRUX_GOOGLE_SIGN_IN] =
      std::make_unique<permissions::CruxGoogleSignInPermissionContext>(
          profile);
  permission_contexts[ContentSettingsType::CRUX_OPEN_AI_CHAT] =
      std::make_unique<permissions::CruxOpenAIChatPermissionContext>(profile);

  if (base::FeatureList::IsEnabled(
          permissions::features::kPermissionLifetime)) {
    auto factory =
        base::BindRepeating(&PermissionLifetimeManagerFactory::GetForProfile);
    for (auto& permission_context : permission_contexts) {
      permission_context.second->SetPermissionLifetimeManagerFactory(factory);
    }
  }

  return std::make_unique<permissions::PermissionManager>(
      profile, std::move(permission_contexts));
}

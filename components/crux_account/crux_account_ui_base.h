/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_BASE_H_
#define CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_BASE_H_

#include <utility>

#include "base/check.h"
#include "base/check_deref.h"
#include "base/containers/span.h"
#include "base/functional/callback_forward.h"
#include "base/functional/callback_helpers.h"
#include "base/memory/raw_ref.h"
#include "crux/components/crux_account/crux_account_constants.h"
#include "crux/components/crux_account/crux_account_service.h"
#include "crux/components/crux_account/features.h"
#include "crux/components/crux_account/mojom/crux_account.mojom.h"
#include "crux/components/crux_account/resources/grit/crux_account_resources.h"
#include "crux/components/crux_account/resources/grit/crux_account_resources_map.h"
#include "crux/components/constants/webui_url_constants.h"
#include "crux/components/password_strength_meter/password_strength_meter.h"
#include "crux/components/password_strength_meter/password_strength_meter.mojom.h"
#include "build/build_config.h"
#include "components/grit/crux_components_resources.h"
#include "components/grit/crux_components_webui_strings.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/base/webui/resource_path.h"

// Template base class for Crux Account WebUI controllers.
//
// `CruxAccountUIBase` encapsulates shared setup logic for Crux Account WebUIs
// across desktop, Android, and iOS. It streamlines the creation and
// configuration of a WebUIDataSource.
//
// Intended to be subclassed with the appropriate WebUIDataSource and
// CruxAccountServiceFactory types.
template <typename WebUIDataSource, typename CruxAccountServiceFactory>
class CruxAccountUIBase {
 public:
  template <typename Profile>
  explicit CruxAccountUIBase(
      Profile* profile,
      base::OnceCallback<void(WebUIDataSource*,
                              base::span<const webui::ResourcePath>,
                              int)> setup_webui_data_source = base::DoNothing())
      : crux_account_service_(
            CHECK_DEREF(CruxAccountServiceFactory::GetFor(profile))) {
    CHECK(crux_account::features::IsCruxAccountEnabled());

    auto* source = WebUIDataSource::CreateAndAdd(profile, kCruxAccountHost);
    std::move(setup_webui_data_source)
        .Run(source, kCruxAccountResources,
             IDR_CRUX_ACCOUNT_CRUX_ACCOUNT_PAGE_HTML);
    SetupWebUIDataSource(source);
  }

  void BindInterface(mojo::PendingReceiver<crux_account::mojom::Authentication>
                         pending_receiver) {
    crux_account_service_->BindInterface(std::move(pending_receiver));
  }

  void BindInterface(mojo::PendingReceiver<
                     password_strength_meter::mojom::PasswordStrengthMeter>
                         pending_receiver) {
    password_strength_meter::BindInterface(std::move(pending_receiver));
  }

 private:
  void SetupWebUIDataSource(WebUIDataSource* source) {
    source->OverrideContentSecurityPolicy(
        network::mojom::CSPDirectiveName::ScriptSrc,
        "script-src chrome://resources 'self' 'wasm-unsafe-eval';");
    source->OverrideContentSecurityPolicy(
        network::mojom::CSPDirectiveName::RequireTrustedTypesFor,
        "require-trusted-types-for 'script';");
    source->OverrideContentSecurityPolicy(
        network::mojom::CSPDirectiveName::TrustedTypes,
        "trusted-types lit-html-desktop;");

    source->UseStringsJs();
    source->EnableReplaceI18nInJS();

    source->AddResourcePaths(kCruxAccountResources);
    source->SetDefaultResource(IDR_CRUX_ACCOUNT_CRUX_ACCOUNT_PAGE_HTML);

    source->AddLocalizedStrings(webui::kCruxAccountStrings);
    source->AddLocalizedStrings(webui::kCruxAccountSharedStrings);

#if BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS)
    // Settings is native on Android/iOS, so this WebUI also serves the account
    // rows as a second page at `crux://account/settings`. Their strings are
    // provided by crux://settings on desktop, so they have to be added here
    // instead.
    source->AddResourcePath(crux_account::kSettingsPath,
                            IDR_CRUX_ACCOUNT_CRUX_ACCOUNT_SETTINGS_PAGE_HTML);
    source->AddLocalizedStrings(webui::kCruxAccountSettingsStrings);
#endif

    source->AddResourcePath("full_crux_brand.svg",
                            IDR_CRUX_ACCOUNT_IMAGES_FULL_CRUX_BRAND_SVG);
    source->AddResourcePath("full_crux_brand_dark.svg",
                            IDR_CRUX_ACCOUNT_IMAGES_FULL_CRUX_BRAND_DARK_SVG);
  }

 private:
  const raw_ref<crux_account::CruxAccountService> crux_account_service_;
};

#endif  // CRUX_COMPONENTS_CRUX_ACCOUNT_CRUX_ACCOUNT_UI_BASE_H_

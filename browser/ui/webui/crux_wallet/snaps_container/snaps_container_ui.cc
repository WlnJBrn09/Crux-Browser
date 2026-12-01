/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_wallet/snaps_container/snaps_container_ui.h"

#include <memory>
#include <utility>

#include "base/strings/strcat.h"
#include "crux/browser/crux_wallet/crux_wallet_service_factory.h"
#include "crux/components/crux_wallet/browser/crux_wallet_service.h"
#include "crux/components/crux_wallet/browser/snap_service.h"
#include "crux/components/crux_wallet/common/common_utils.h"
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#include "crux/components/snaps_container/resources/grit/snaps_container_generated_map.h"
#include "chrome/browser/profiles/profile.h"
#include "components/grit/crux_components_resources.h"
#include "content/public/browser/web_ui_data_source.h"
#include "content/public/common/url_constants.h"
#include "services/network/public/mojom/content_security_policy.mojom.h"
#include "ui/webui/webui_util.h"
#include "url/gurl.h"

namespace crux_wallet {

SnapsContainerUI::SnapsContainerUI(content::WebUI* web_ui)
    : ui::MojoWebUIController(web_ui, /*enable_chrome_send=*/false) {
  auto* profile = Profile::FromWebUI(web_ui);
  auto* source =
      content::WebUIDataSource::CreateAndAdd(profile, kSnapsContainerHost);
  webui::SetupWebUIDataSource(source, base::span(kSnapsContainerGenerated),
                              IDR_CRUX_WALLET_SNAPS_CONTAINER_HTML);
  // Required for the chrome-untrusted://snap-host child frame.
  web_ui->AddRequestableScheme(content::kChromeUIUntrustedScheme);
  source->OverrideContentSecurityPolicy(
      network::mojom::CSPDirectiveName::FrameSrc,
      base::StrCat({"frame-src ", kUntrustedSnapURL, ";"}));
  // Without a frame ancestor the data source serves `frame-ancestors 'none'`
  // and X-Frame-Options: DENY, blocking the wallet page's hidden host iframe.
  source->AddFrameAncestor(GURL(kCruxUIWalletPageURL));
}

SnapsContainerUI::~SnapsContainerUI() = default;
WEB_UI_CONTROLLER_TYPE_IMPL(SnapsContainerUI)

void SnapsContainerUI::BindInterface(
    mojo::PendingReceiver<mojom::SnapService> receiver) {
  if (!IsSnapFeatureEnabled()) {
    return;
  }
  auto* profile = Profile::FromWebUI(web_ui());
  if (auto* wallet_service =
          CruxWalletServiceFactory::GetServiceForContext(profile)) {
    if (auto* snap_service = wallet_service->snap_service()) {
      snap_service->Bind(std::move(receiver));
    }
  }
}

SnapsContainerUIConfig::SnapsContainerUIConfig()
    : DefaultWebUIConfig(content::kChromeUIScheme, kSnapsContainerHost) {}

bool SnapsContainerUIConfig::IsWebUIEnabled(
    content::BrowserContext* browser_context) {
  // Reachable both as the wallet page's hidden iframe and as its own tab.
  return IsSnapFeatureEnabled();
}

}  // namespace crux_wallet

/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/crux_extensions_browser_client_impl.h"

#include <memory>
#include <tuple>

#include "base/check.h"
#include "crux/browser/crux_global_features.h"
#include "crux/browser/extensions/crux_extensions_browser_api_provider.h"
#include "crux/components/extension_malware_blocklist/browser/extension_malware_blocklist.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/extensions/chrome_component_extension_resource_manager.h"
#include "chrome/browser/global_features.h"

namespace extensions {

CruxExtensionsBrowserClientImpl::CruxExtensionsBrowserClientImpl() {
  AddAPIProvider(std::make_unique<CruxExtensionsBrowserAPIProvider>());
}

bool CruxExtensionsBrowserClientImpl::IsMalwareBlocklisted(
    const ExtensionId& extension_id) const {
  auto* blocklist = g_browser_process->GetFeatures()
                        ->crux_global_features()
                        ->extension_malware_blocklist();
  return blocklist && blocklist->IsMalware(extension_id);
}

}  // namespace extensions

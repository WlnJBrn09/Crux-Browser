/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_API_PROVIDER_H_
#define CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_API_PROVIDER_H_

#include "extensions/browser/extensions_browser_api_provider.h"

namespace extensions {

class CruxExtensionsBrowserAPIProvider : public ExtensionsBrowserAPIProvider {
 public:
  CruxExtensionsBrowserAPIProvider();
  CruxExtensionsBrowserAPIProvider(const CruxExtensionsBrowserAPIProvider&) =
      delete;
  CruxExtensionsBrowserAPIProvider& operator=(
      const CruxExtensionsBrowserAPIProvider&) = delete;
  ~CruxExtensionsBrowserAPIProvider() override;

  void RegisterExtensionFunctions(ExtensionFunctionRegistry* registry) override;
};

}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_API_PROVIDER_H_

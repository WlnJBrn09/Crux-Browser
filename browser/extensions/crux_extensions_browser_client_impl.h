/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_CLIENT_IMPL_H_
#define CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_CLIENT_IMPL_H_

#include "chrome/browser/extensions/chrome_extensions_browser_client.h"

namespace extensions {

class CruxExtensionsBrowserClientImpl : public ChromeExtensionsBrowserClient {
 public:
  CruxExtensionsBrowserClientImpl();
  CruxExtensionsBrowserClientImpl(const CruxExtensionsBrowserClientImpl&) =
      delete;
  CruxExtensionsBrowserClientImpl& operator=(
      const CruxExtensionsBrowserClientImpl&) = delete;
  ~CruxExtensionsBrowserClientImpl() override = default;

  // ExtensionsBrowserClient:
  bool IsMalwareBlocklisted(const ExtensionId& extension_id) const override;
};

}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSIONS_BROWSER_CLIENT_IMPL_H_

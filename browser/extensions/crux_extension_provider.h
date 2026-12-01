/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_PROVIDER_H_
#define CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_PROVIDER_H_

#include <string>

#include "extensions/browser/management_policy.h"

namespace extensions {

class CruxExtensionProvider : public ManagementPolicy::Provider {
 public:
  CruxExtensionProvider();
  CruxExtensionProvider(const CruxExtensionProvider&) = delete;
  CruxExtensionProvider& operator=(const CruxExtensionProvider&) = delete;
  ~CruxExtensionProvider() override;
  std::string GetDebugPolicyProviderName() const override;
  bool MustRemainInstalled(const Extension* extension,
                           std::u16string* error) const override;
};

}  // namespace extensions

#endif  // CRUX_BROWSER_EXTENSIONS_CRUX_EXTENSION_PROVIDER_H_

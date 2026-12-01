/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/extensions/crux_extension_provider.h"

#include <string>

#include "base/notreached.h"
#include "extensions/common/constants.h"

namespace extensions {

CruxExtensionProvider::CruxExtensionProvider() = default;

CruxExtensionProvider::~CruxExtensionProvider() = default;

std::string CruxExtensionProvider::GetDebugPolicyProviderName() const {
#if defined(NDEBUG)
  NOTREACHED();
#else
  return "Crux Extension Provider";
#endif
}

bool CruxExtensionProvider::MustRemainInstalled(const Extension* extension,
                                                 std::u16string* error) const {
  return extension->id() == crux_extension_id;
}

}  // namespace extensions

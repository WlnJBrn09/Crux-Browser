/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/translate/crux_translate_utils.h"

#include "crux/components/translate/core/common/crux_translate_features.h"
#include "chrome/browser/profiles/profile.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "extensions/browser/extension_registry.h"
#include "extensions/common/constants.h"
#endif  // BUILDFLAG(ENABLE_EXTENSIONS)

namespace translate {

bool IsTranslateExtensionEnabled(content::BrowserContext* context) {
#if BUILDFLAG(ENABLE_EXTENSIONS)
  return extensions::ExtensionRegistry::Get(context)
      ->enabled_extensions()
      .Contains(google_translate_extension_id);
#else
  return false;
#endif  // BUILDFLAG(ENABLE_EXTENSIONS)
}

}  // namespace translate

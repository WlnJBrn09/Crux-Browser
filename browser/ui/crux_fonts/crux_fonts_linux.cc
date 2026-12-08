/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_fonts/crux_fonts_linux.h"

#include <fontconfig/fontconfig.h>

#include "base/base_paths.h"
#include "base/files/file_path.h"
#include "base/files/file_util.h"
#include "base/logging.h"
#include "base/path_service.h"
#include "ui/gfx/linux/fontconfig_util.h"

namespace crux_fonts {

void RegisterBundledFonts() {
  base::FilePath exe_dir;
  if (!base::PathService::Get(base::DIR_EXE, &exe_dir)) {
    return;
  }
  const base::FilePath fonts = exe_dir.Append("fonts");
  if (!base::DirectoryExists(fonts)) {
    return;
  }
  if (!FcConfigAppFontAddDir(
          gfx::GetGlobalFontConfig(),
          reinterpret_cast<const FcChar8*>(fonts.value().c_str()))) {
    LOG(WARNING) << "Could not load the bundled fonts in " << fonts;
  }
}

}  // namespace crux_fonts

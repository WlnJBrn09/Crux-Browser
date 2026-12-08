/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMMON_IMPORTER_CHROME_IMPORTER_UTILS_H_
#define CRUX_COMMON_IMPORTER_CHROME_IMPORTER_UTILS_H_

#include <optional>
#include <string>
#include <vector>

#include "base/files/file_path.h"
#include "base/values.h"
#include "build/build_config.h"
#include "components/user_data_importer/common/importer_type.h"
#include "extensions/buildflags/buildflags.h"

// Chrome / Chromium paths
// https://chromium.googlesource.com/chromium/src/+/HEAD/docs/user_data_dir.md
base::FilePath GetChromeUserDataFolder();
base::FilePath GetChromeBetaUserDataFolder();
base::FilePath GetChromeDevUserDataFolder();
#if !BUILDFLAG(IS_LINUX)
// Canary is not available on Linux
base::FilePath GetCanaryUserDataFolder();
#endif
base::FilePath GetChromiumUserDataFolder();

base::FilePath GetEdgeUserDataFolder();

base::FilePath GetVivaldiUserDataFolder();
base::FilePath GetOperaUserDataFolder();
base::FilePath GetYandexUserDataFolder();
base::FilePath GetWhaleUserDataFolder();
base::FilePath GetCruxUserDataFolder();

#if BUILDFLAG(IS_LINUX)
base::FilePath GetOperaSnapUserDataFolder();

struct ChromiumImportSource {
  base::FilePath user_data_folder;
  std::string browser_name;
  user_data_importer::ImporterType importer_type;
};
std::vector<ChromiumImportSource> GetAdditionalChromiumImportSources();
#endif
base::ListValue GetChromeSourceProfiles(const base::FilePath& local_state);
bool ChromeImporterCanImport(const base::FilePath& profile,
                             user_data_importer::ImporterType type,
                             uint16_t* services_supported);

#if BUILDFLAG(ENABLE_EXTENSIONS_CORE)
std::optional<std::vector<std::string>> GetImportableChromeExtensionsList(
    const base::FilePath& profile_path);
#endif

#endif  // CRUX_COMMON_IMPORTER_CHROME_IMPORTER_UTILS_H_

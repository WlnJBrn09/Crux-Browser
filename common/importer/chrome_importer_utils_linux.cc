/* Copyright (c) 2018 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/common/importer/chrome_importer_utils.h"

#include "base/base_paths.h"
#include "base/environment.h"
#include "base/files/file_path.h"
#include "base/nix/xdg_util.h"
#include "base/path_service.h"

namespace {

base::FilePath GetConfigFolder() {
  auto env = base::Environment::Create();
  return base::nix::GetXDGDirectory(env.get(), base::nix::kXdgConfigHomeEnvVar,
                                    ".config");
}

}  // namespace

base::FilePath GetChromeUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("google-chrome");

  return result;
}

base::FilePath GetChromeBetaUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("google-chrome-beta");

  return result;
}

base::FilePath GetChromeDevUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("google-chrome-unstable");

  return result;
}

base::FilePath GetVivaldiUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  return result.Append(".config").Append("vivaldi");
}

base::FilePath GetChromiumUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("chromium");

  return result;
}

base::FilePath GetEdgeUserDataFolder() {
  return GetConfigFolder().Append("microsoft-edge");
}

std::vector<ChromiumImportSource> GetAdditionalChromiumImportSources() {
  const auto config = GetConfigFolder();
  const auto flatpak =
      base::PathService::CheckedGet(base::DIR_HOME).Append(".var/app");
  // These sources share the Chromium bookmark/history and extension formats.
  return {
      {config.Append("BraveSoftware/Brave-Browser"), "Brave",
       user_data_importer::TYPE_CHROME},
      {config.Append("BraveSoftware/Brave-Browser-Beta"), "Brave Beta",
       user_data_importer::TYPE_CHROME},
      {config.Append("BraveSoftware/Brave-Browser-Nightly"), "Brave Nightly",
       user_data_importer::TYPE_CHROME},
      {flatpak.Append("com.brave.Browser/config/BraveSoftware/Brave-Browser"),
       "Brave (Flatpak)", user_data_importer::TYPE_CHROME},
      {config.Append("microsoft-edge-beta"), "Microsoft Edge Beta",
       user_data_importer::TYPE_EDGE_CHROMIUM},
      {config.Append("microsoft-edge-dev"), "Microsoft Edge Dev",
       user_data_importer::TYPE_EDGE_CHROMIUM},
      {flatpak.Append("com.microsoft.Edge/config/microsoft-edge"),
       "Microsoft Edge (Flatpak)", user_data_importer::TYPE_EDGE_CHROMIUM},
  };
}

base::FilePath GetOperaUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("opera");

  return result;
}

base::FilePath GetOperaSnapUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append("snap");
  result = result.Append("opera");
  result = result.Append("current");
  result = result.Append(".config");
  result = result.Append("opera");

  return result;
}

base::FilePath GetYandexUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("yandex-browser");

  return result;
}

base::FilePath GetWhaleUserDataFolder() {
  base::FilePath result;
  if (!base::PathService::Get(base::DIR_HOME, &result)) {
    return base::FilePath();
  }

  result = result.Append(".config");
  result = result.Append("naver-whale");

  return result;
}

base::FilePath GetCruxUserDataFolder() {
  base::FilePath result = base::PathService::CheckedGet(base::DIR_HOME);

  result = result.Append(".config");
  result = result.Append("CruxSoftware");
  result = result.Append("Crux-Browser");

  return result;
}

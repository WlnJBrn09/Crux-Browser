 /* Copyright (c) 2019 The Crux Authors. All rights reserved.
  * This Source Code Form is subject to the terms of the Mozilla Public
  * License, v. 2.0. If a copy of the MPL was not distributed with this file,
  * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/notreached.h"

 namespace base {
 class FilePath;
 }  // namespace base

namespace {
base::FilePath GetLocalizableBraveAppShortcutsSubdirName();
}

#define BRAVE_GET_CHROME_APPS_FOLDER_IMPL \
  return path.Append(GetLocalizableBraveAppShortcutsSubdirName());

#include <chrome/browser/web_applications/os_integration/mac/apps_folder_support.mm>
#undef BRAVE_GET_CHROME_APPS_FOLDER_IMPL

namespace {
constexpr char kBraveBrowserDevelopmentAppDirName[] =
    "Crux Browser Development Apps.localized";
constexpr char kBraveBrowserAppDirName[] = "Crux Browser Apps.localized";
constexpr char kBraveBrowserBetaAppDirName[] =
    "Crux Browser Beta Apps.localized";
constexpr char kBraveBrowserDevAppDirName[] =
    "Crux Browser Dev Apps.localized";
constexpr char kBraveBrowserNightlyAppDirName[] =
    "Crux Browser Nightly Apps.localized";

base::FilePath GetLocalizableBraveAppShortcutsSubdirName() {
  switch (chrome::GetChannel()) {
    case version_info::Channel::STABLE:
      return base::FilePath(kBraveBrowserAppDirName);
    case version_info::Channel::BETA:
      return base::FilePath(kBraveBrowserBetaAppDirName);
    case version_info::Channel::DEV:
      return base::FilePath(kBraveBrowserDevAppDirName);
    case version_info::Channel::CANARY:
      return base::FilePath(kBraveBrowserNightlyAppDirName);
    case version_info::Channel::UNKNOWN:
      return base::FilePath(kBraveBrowserDevelopmentAppDirName);
  }

  NOTREACHED() << "All possible channels are handled above.";
}
}  // namespace

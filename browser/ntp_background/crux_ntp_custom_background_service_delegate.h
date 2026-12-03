// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_DELEGATE_H_
#define CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_DELEGATE_H_

#include <memory>
#include <string>

#include "base/functional/callback.h"
#include "base/functional/callback_helpers.h"
#include "base/gtest_prod_util.h"
#include "base/memory/raw_ptr.h"
#include "crux/components/ntp_background_images/browser/wallpapers/ntp_custom_background_delegate.h"

class CustomBackgroundFileManager;
class Profile;

class CruxNTPCustomBackgroundServiceDelegate
    : public ntp_background_images::NTPCustomBackgroundDelegate {
 public:
  explicit CruxNTPCustomBackgroundServiceDelegate(Profile* profile);
  ~CruxNTPCustomBackgroundServiceDelegate() override;
  CruxNTPCustomBackgroundServiceDelegate(
      const CruxNTPCustomBackgroundServiceDelegate&) = delete;
  CruxNTPCustomBackgroundServiceDelegate& operator=(
      const CruxNTPCustomBackgroundServiceDelegate&) = delete;

 private:
  FRIEND_TEST_ALL_PREFIXES(CruxNTPCustomBackgroundServiceDelegateUnitTest,
                           MigrationSuccess);
  FRIEND_TEST_ALL_PREFIXES(CruxNTPCustomBackgroundServiceDelegateUnitTest,
                           MigrationFail);
  FRIEND_TEST_ALL_PREFIXES(CruxNTPCustomBackgroundServiceDelegateUnitTest,
                           WallpaperUrlResolvesInsideDirectory);
  FRIEND_TEST_ALL_PREFIXES(CruxNTPCustomBackgroundServiceDelegateUnitTest,
                           WallpaperUrlTraversalRejected);

  bool ShouldMigrateCustomImagePref() const;
  void MigrateCustomImage(
      base::OnceCallback<void(bool)> callback = base::DoNothing());

  // NTPCustomBackgroundDelegate overrides:
  bool IsCustomImageBackgroundEnabled() const override;
  base::FilePath GetCustomBackgroundImageLocalFilePath(
      const GURL& url) const override;
  GURL GetCustomBackgroundImageURL() const override;
  bool IsColorBackgroundEnabled() const override;
  std::string GetColor() const override;
  bool ShouldUseRandomValue() const override;
  bool HasPreferredCruxBackground() const override;
  base::DictValue GetPreferredCruxBackground() const override;

  raw_ptr<Profile> profile_ = nullptr;

  std::unique_ptr<CustomBackgroundFileManager> file_manager_;
};

#endif  // CRUX_BROWSER_NTP_BACKGROUND_CRUX_NTP_CUSTOM_BACKGROUND_SERVICE_DELEGATE_H_

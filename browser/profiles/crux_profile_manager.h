/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_PROFILES_CRUX_PROFILE_MANAGER_H_
#define CRUX_BROWSER_PROFILES_CRUX_PROFILE_MANAGER_H_

#include "chrome/browser/profiles/profile_manager.h"

class CruxProfileManager : public ProfileManager {
 public:
  explicit CruxProfileManager(const base::FilePath& user_data_dir);
  CruxProfileManager(const CruxProfileManager&) = delete;
  CruxProfileManager& operator=(const CruxProfileManager&) = delete;

  size_t GetNumberOfProfiles() override;
  void InitProfileUserPrefs(Profile* profile) override;
  void SetNonPersonalProfilePrefs(Profile* profile) override;
  bool IsAllowedProfilePath(const base::FilePath& path) const override;
  bool LoadProfileByPath(const base::FilePath& profile_path,
                         bool incognito,
                         ProfileLoadedCallback callback) override;
  void SetProfileAsLastUsed(Profile* last_active) override;

 protected:
  void DoFinalInitForServices(Profile* profile,
                              bool go_off_the_record) override;

};

class CruxProfileManagerWithoutInit : public CruxProfileManager {
 public:
  CruxProfileManagerWithoutInit(const CruxProfileManagerWithoutInit&) =
      delete;
  CruxProfileManagerWithoutInit& operator=(
      const CruxProfileManagerWithoutInit&) = delete;
  explicit CruxProfileManagerWithoutInit(const base::FilePath& user_data_dir);
};

#endif  // CRUX_BROWSER_PROFILES_CRUX_PROFILE_MANAGER_H_

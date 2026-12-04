// Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/settings/crux_profiles_handler.h"

#include "base/functional/bind.h"
#include "base/values.h"
#include "chrome/browser/ui/profiles/profile_picker.h"
#include "content/public/browser/web_ui.h"

CruxProfilesHandler::CruxProfilesHandler() = default;
CruxProfilesHandler::~CruxProfilesHandler() = default;

void CruxProfilesHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "openProfilePicker",
      base::BindRepeating(&CruxProfilesHandler::HandleOpenProfilePicker,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "addProfile", base::BindRepeating(&CruxProfilesHandler::HandleAddProfile,
                                        base::Unretained(this)));
}

void CruxProfilesHandler::HandleOpenProfilePicker(
    const base::ListValue& args) {
  ProfilePicker::Show(ProfilePicker::Params::FromEntryPoint(
      ProfilePicker::EntryPoint::kProfileMenuManageProfiles));
}

void CruxProfilesHandler::HandleAddProfile(const base::ListValue& args) {
  ProfilePicker::Show(ProfilePicker::Params::FromEntryPoint(
      ProfilePicker::EntryPoint::kProfileMenuAddNewProfile));
}

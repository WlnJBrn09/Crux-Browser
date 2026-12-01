/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_GCM_DRIVER_CRUX_GCM_CHANNEL_STATUS_H_
#define CRUX_BROWSER_GCM_DRIVER_CRUX_GCM_CHANNEL_STATUS_H_

#include "base/memory/raw_ptr.h"
#include "base/supports_user_data.h"

class Profile;

namespace gcm {

class CruxGCMChannelStatus : public base::SupportsUserData::Data {
 public:
  explicit CruxGCMChannelStatus(Profile* profile, bool enabled);
  static CruxGCMChannelStatus* GetForProfile(Profile *profile);

  bool IsGCMEnabled() const;
  void UpdateGCMDriverStatus();

 private:
  raw_ptr<Profile> profile_ = nullptr;
  bool gcm_enabled_;
};

}  // namespace gcm

#endif  // CRUX_BROWSER_GCM_DRIVER_CRUX_GCM_CHANNEL_STATUS_H_

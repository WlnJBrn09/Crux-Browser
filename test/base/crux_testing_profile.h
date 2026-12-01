/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_TEST_BASE_CRUX_TESTING_PROFILE_H_
#define CRUX_TEST_BASE_CRUX_TESTING_PROFILE_H_

#include "chrome/test/base/testing_profile.h"

class CruxTestingProfile : public TestingProfile {
 public:
  CruxTestingProfile();
  CruxTestingProfile(const base::FilePath& path,
                      Delegate* delegate,
                      CreateMode create_mode);
  ~CruxTestingProfile() override = default;
};

#endif  // CRUX_TEST_BASE_CRUX_TESTING_PROFILE_H_

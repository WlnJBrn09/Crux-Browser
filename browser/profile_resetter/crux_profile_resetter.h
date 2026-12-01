/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_PROFILE_RESETTER_CRUX_PROFILE_RESETTER_H_
#define CRUX_BROWSER_PROFILE_RESETTER_CRUX_PROFILE_RESETTER_H_

#include "chrome/browser/profile_resetter/profile_resetter.h"

// Reset crux specific prefs.
class CruxProfileResetter : public ProfileResetter {
 public:
  using ProfileResetter::ProfileResetter;
  CruxProfileResetter(const CruxProfileResetter&) = delete;
  CruxProfileResetter& operator=(const CruxProfileResetter&) = delete;
  ~CruxProfileResetter() override;

  // ProfileResetter overrides:
  void ResetDefaultSearchEngine() override;
};

#endif  // CRUX_BROWSER_PROFILE_RESETTER_CRUX_PROFILE_RESETTER_H_

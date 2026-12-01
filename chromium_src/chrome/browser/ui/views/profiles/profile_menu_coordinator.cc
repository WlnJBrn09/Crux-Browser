/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/profiles/crux_incognito_menu_view.h"
#include "crux/browser/ui/views/profiles/crux_profile_menu_view.h"

#include "chrome/browser/ui/views/profiles/incognito_menu_view.h"
#include "chrome/browser/ui/views/profiles/profile_menu_view.h"

#define IncognitoMenuView CruxIncognitoMenuView
#define ProfileMenuView CruxProfileMenuView
#include <chrome/browser/ui/views/profiles/profile_menu_coordinator.cc>
#undef IncognitoMenuView
#undef ProfileMenuView

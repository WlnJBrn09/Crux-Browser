/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_STARTUP_CRUX_STARTUP_TAB_PROVIDER_IMPL_H_
#define CRUX_BROWSER_UI_STARTUP_CRUX_STARTUP_TAB_PROVIDER_IMPL_H_

#include "chrome/browser/ui/startup/startup_tab_provider.h"

class StartupBrowserCreator;

class CruxStartupTabProviderImpl : public StartupTabProviderImpl {
 public:
  CruxStartupTabProviderImpl() = default;
  CruxStartupTabProviderImpl(const CruxStartupTabProviderImpl&) = delete;
  CruxStartupTabProviderImpl& operator=(const CruxStartupTabProviderImpl&) =
      delete;

  // StartupTabProvider:
  StartupTabs GetDistributionFirstRunTabs(
      StartupBrowserCreator* browser_creator) const override;
  StartupTabs GetCommandLineTabs(const base::CommandLine& command_line,
                                 const base::FilePath& cur_dir,
                                 Profile* profile) const override;
};

#endif  // CRUX_BROWSER_UI_STARTUP_CRUX_STARTUP_TAB_PROVIDER_IMPL_H_

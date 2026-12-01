/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_clear_browsing_data_handler.h"
#include "crux/browser/ui/webui/settings/crux_import_data_handler.h"
#include "crux/browser/ui/webui/settings/crux_search_engines_handler.h"
#include "crux/browser/ui/webui/settings/crux_site_settings_handler.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "chrome/browser/regional_capabilities/regional_capabilities_service_factory.h"
#include "chrome/browser/ui/webui/settings/hats_handler.h"
#include "chrome/browser/ui/webui/settings/settings_secure_dns_handler.h"
#include "chrome/browser/ui/webui/settings/site_settings_handler.h"

#if BUILDFLAG(IS_WIN) && BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/ui/webui/settings/crux_settings_secure_dns_handler.h"

#define SecureDnsHandler CruxSecureDnsHandler
#endif  // BUILDFLAG(IS_WIN) && BUILDFLAG(ENABLE_CRUX_VPN)

#define SiteSettingsHandler CruxSiteSettingsHandler
#define ImportDataHandler CruxImportDataHandler
#define SearchEnginesHandler CruxSearchEnginesHandler>(profile, regional_capabilities::RegionalCapabilitiesServiceFactory::GetForProfile(profile))); \
  if (false) AddSettingsPageUIHandler(std::make_unique<SearchEnginesHandler

#define ClearBrowsingDataHandler CruxClearBrowsingDataHandler
#include <chrome/browser/ui/webui/settings/settings_ui.cc>
#undef ClearBrowsingDataHandler
#undef SearchEnginesHandler
#undef ImportDataHandler
#undef SiteSettingsHandler
#if BUILDFLAG(IS_WIN) && BUILDFLAG(ENABLE_CRUX_VPN)
#undef SecureDnsHandler
#endif  // BUILDFLAG(IS_WIN) && BUILDFLAG(ENABLE_CRUX_VPN)

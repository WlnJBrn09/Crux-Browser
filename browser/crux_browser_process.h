/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

// This interface is for managing the global services of the application. Each
// service is lazily created when requested the first time. The service getters
// will return NULL if the service is not available, so callers must check for
// this condition.

#ifndef CRUX_BROWSER_CRUX_BROWSER_PROCESS_H_
#define CRUX_BROWSER_CRUX_BROWSER_PROCESS_H_

#include "crux/browser/crux_stats/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/request_otr/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "build/build_config.h"
#include "extensions/buildflags/buildflags.h"

namespace crux {
class CruxReferralsService;
class URLSanitizerComponentInstaller;
}  // namespace crux

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
namespace crux_vpn {
class CruxVPNConnectionManager;
}  // namespace crux_vpn
#endif

namespace crux_component_updater {
class LocalDataFilesService;
}  // namespace crux_component_updater

namespace crux_shields {
class AdBlockService;
}  // namespace crux_shields

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
namespace crux_stats {
class CruxStatsUpdater;
}  // namespace crux_stats
#endif

namespace debounce {
class DebounceComponentInstaller;
}  // namespace debounce

namespace https_upgrade_exceptions {
class HttpsUpgradeExceptionsService;
}  // namespace https_upgrade_exceptions

namespace misc_metrics {
class ProcessMiscMetrics;
}  // namespace misc_metrics

namespace request_otr {
#if BUILDFLAG(ENABLE_REQUEST_OTR)
class RequestOTRComponentInstallerPolicy;
#endif
}  // namespace request_otr

namespace ntp_background_images {
class NTPBackgroundImagesService;
}  // namespace ntp_background_images

namespace p3a {
class P3AService;
}  // namespace p3a

namespace tor {
class CruxTorClientUpdater;
class CruxTorPluggableTransportUpdater;
}  // namespace tor

namespace speedreader {
class SpeedreaderRewriterService;
}

#if BUILDFLAG(ENABLE_CRUX_ADS)
namespace crux_ads {
class CruxStatsHelper;
class ResourceComponent;
}  // namespace crux_ads
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

class CruxBrowserProcess {
 public:
  CruxBrowserProcess();
  virtual ~CruxBrowserProcess();
  virtual void StartCruxServices() = 0;
  virtual crux_shields::AdBlockService* ad_block_service() = 0;
  virtual https_upgrade_exceptions::HttpsUpgradeExceptionsService*
  https_upgrade_exceptions_service() = 0;
  virtual debounce::DebounceComponentInstaller*
  debounce_component_installer() = 0;
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  virtual request_otr::RequestOTRComponentInstallerPolicy*
  request_otr_component_installer() = 0;
#endif
  virtual crux::URLSanitizerComponentInstaller*
  URLSanitizerComponentInstaller() = 0;
  virtual crux_component_updater::LocalDataFilesService*
  local_data_files_service() = 0;
#if BUILDFLAG(ENABLE_TOR)
  virtual tor::CruxTorClientUpdater* tor_client_updater() = 0;
  virtual tor::CruxTorPluggableTransportUpdater*
  tor_pluggable_transport_updater() = 0;
#endif
  virtual p3a::P3AService* p3a_service() = 0;
  virtual crux::CruxReferralsService* crux_referrals_service() = 0;
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  virtual crux_stats::CruxStatsUpdater* crux_stats_updater() = 0;
#endif
#if BUILDFLAG(ENABLE_CRUX_ADS)
  virtual crux_ads::CruxStatsHelper* ads_crux_stats_helper() = 0;
  virtual crux_ads::ResourceComponent* resource_component() = 0;
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  virtual ntp_background_images::NTPBackgroundImagesService*
  ntp_background_images_service() = 0;
#if BUILDFLAG(ENABLE_SPEEDREADER)
  virtual speedreader::SpeedreaderRewriterService*
  speedreader_rewriter_service() = 0;
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
  virtual crux_vpn::CruxVPNConnectionManager*
  crux_vpn_connection_manager() = 0;
#endif
  virtual misc_metrics::ProcessMiscMetrics* process_misc_metrics() = 0;
};

extern CruxBrowserProcess* g_crux_browser_process;

#endif  // CRUX_BROWSER_CRUX_BROWSER_PROCESS_H_

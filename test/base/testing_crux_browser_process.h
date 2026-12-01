/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// An implementation of CruxBrowserProcess for unit tests that fails for most
// services. By preventing creation of services, we reduce dependencies and
// keep the profile clean. Clients of this class must handle the NULL return
// value, however.

#ifndef CRUX_TEST_BASE_TESTING_CRUX_BROWSER_PROCESS_H_
#define CRUX_TEST_BASE_TESTING_CRUX_BROWSER_PROCESS_H_

#include <stdint.h>

#include <memory>
#include <string>

#include "crux/browser/crux_browser_process.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"

namespace crux_shields {
class AdBlockService;
}

namespace crux_vpn {
class CruxVPNConnectionManager;
}

class TestingCruxBrowserProcess : public CruxBrowserProcess {
 public:
  // Initializes |g_crux_browser_process| with a new
  // TestingCruxBrowserProcess.
  static void CreateInstance();

  // Cleanly destroys |g_crux_browser_process|.
  static void DeleteInstance();

  // Convenience method to get g_crux_browser_process as a
  // TestingCruxBrowserProcess*.
  static TestingCruxBrowserProcess* GetGlobal();

  // Convenience method to both teardown and destroy the TestingBrowserProcess
  // instance
  static void TearDownAndDeleteInstance();

  TestingCruxBrowserProcess(const TestingCruxBrowserProcess&) = delete;
  TestingCruxBrowserProcess& operator=(const TestingCruxBrowserProcess&) =
      delete;

  // CruxBrowserProcess overrides:
  void StartCruxServices() override;
  crux_shields::AdBlockService* ad_block_service() override;
  debounce::DebounceComponentInstaller* debounce_component_installer() override;
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  request_otr::RequestOTRComponentInstallerPolicy*
  request_otr_component_installer() override;
#endif
  crux::URLSanitizerComponentInstaller* URLSanitizerComponentInstaller()
      override;
  https_upgrade_exceptions::HttpsUpgradeExceptionsService*
  https_upgrade_exceptions_service() override;
  crux_component_updater::LocalDataFilesService* local_data_files_service()
      override;
#if BUILDFLAG(ENABLE_TOR)
  tor::CruxTorClientUpdater* tor_client_updater() override;
  tor::CruxTorPluggableTransportUpdater* tor_pluggable_transport_updater()
      override;
#endif
  p3a::P3AService* p3a_service() override;
  crux::CruxReferralsService* crux_referrals_service() override;
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  crux_stats::CruxStatsUpdater* crux_stats_updater() override;
#endif
#if BUILDFLAG(ENABLE_CRUX_ADS)
  crux_ads::CruxStatsHelper* ads_crux_stats_helper() override;
  crux_ads::ResourceComponent* resource_component() override;
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)
  ntp_background_images::NTPBackgroundImagesService*
  ntp_background_images_service() override;
#if BUILDFLAG(ENABLE_SPEEDREADER)
  speedreader::SpeedreaderRewriterService* speedreader_rewriter_service()
      override;
#endif
#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
  crux_vpn::CruxVPNConnectionManager* crux_vpn_connection_manager() override;
  void SetCruxVPNConnectionManagerForTesting(
      std::unique_ptr<crux_vpn::CruxVPNConnectionManager> manager);
#endif
  misc_metrics::ProcessMiscMetrics* process_misc_metrics() override;

  // Populate the mock process with services. Consumer is responsible for
  // cleaning these up after completion of a test.
  void SetAdBlockService(std::unique_ptr<crux_shields::AdBlockService>);

 private:
  // Perform necessary cleanup prior to destruction of |g_browser_process|
  static void StartTearDown();

  // See CreateInstance() and DestroyInstance() above.
  TestingCruxBrowserProcess();
  ~TestingCruxBrowserProcess() override;

  std::unique_ptr<crux_shields::AdBlockService> ad_block_service_;

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
  std::unique_ptr<crux_vpn::CruxVPNConnectionManager>
      crux_vpn_connection_manager_;
#endif
};

class TestingCruxBrowserProcessInitializer {
 public:
  TestingCruxBrowserProcessInitializer();
  TestingCruxBrowserProcessInitializer(
      const TestingCruxBrowserProcessInitializer&) = delete;
  TestingCruxBrowserProcessInitializer& operator=(
      const TestingCruxBrowserProcessInitializer&) = delete;
  ~TestingCruxBrowserProcessInitializer();
};

#endif  // CRUX_TEST_BASE_TESTING_CRUX_BROWSER_PROCESS_H_

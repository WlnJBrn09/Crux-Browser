/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/test/base/testing_crux_browser_process.h"

#include <utility>

#include "base/check.h"
#include "base/files/file_path.h"
#include "base/functional/callback_helpers.h"
#include "base/memory/scoped_refptr.h"
#include "base/task/sequenced_task_runner.h"
#include "base/task/thread_pool.h"
#include "crux/components/crux_origin/crux_origin_policy_manager.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
#include "crux/components/crux_vpn/browser/connection/crux_vpn_connection_manager.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_manager.h"
#endif

namespace tor {
class CruxTorClientUpdater;
}

// static
TestingCruxBrowserProcess* TestingCruxBrowserProcess::GetGlobal() {
  return static_cast<TestingCruxBrowserProcess*>(g_crux_browser_process);
}

// static
void TestingCruxBrowserProcess::CreateInstance() {
  DCHECK(!g_crux_browser_process);
  TestingCruxBrowserProcess* process = new TestingCruxBrowserProcess;
  g_crux_browser_process = process;
}

// static
void TestingCruxBrowserProcess::DeleteInstance() {
  CruxBrowserProcess* browser_process = g_crux_browser_process;
  g_crux_browser_process = nullptr;
  delete browser_process;
}

// static
void TestingCruxBrowserProcess::StartTearDown() {
  // Reset CruxOriginPolicyManager to prevent dangling pointer to local_state_.
  crux_origin::CruxOriginPolicyManager::GetInstance()->Shutdown();
#if BUILDFLAG(ENABLE_TOR)
  // TorProfileManager is a base::NoDestructor singleton whose
  // TorBrowserCollectionObserver observes GlobalBrowserCollection for the
  // process lifetime. In tests the collection is owned by the per-test
  // GlobalFeatures and is destroyed at OnTestEnd, which would leave the
  // singleton's ScopedObservation dangling. Mirrors the Shutdown() call in
  // ~CruxBrowserProcessImpl().
  TorProfileManager::GetInstance().Shutdown();
#endif
}

// static
void TestingCruxBrowserProcess::TearDownAndDeleteInstance() {
  TestingCruxBrowserProcess::StartTearDown();
  TestingCruxBrowserProcess::DeleteInstance();
}

TestingCruxBrowserProcess::TestingCruxBrowserProcess() = default;

TestingCruxBrowserProcess::~TestingCruxBrowserProcess() = default;

void TestingCruxBrowserProcess::StartCruxServices() {}

crux_shields::AdBlockService* TestingCruxBrowserProcess::ad_block_service() {
  if (!ad_block_service_) {
    scoped_refptr<base::SequencedTaskRunner> task_runner(
        base::ThreadPool::CreateSequencedTaskRunner(
            {base::MayBlock(), base::TaskPriority::USER_BLOCKING,
             base::TaskShutdownBehavior::SKIP_ON_SHUTDOWN}));
    ad_block_service_ = std::make_unique<crux_shields::AdBlockService>(
        /*local_state*/ nullptr, /*locale*/ "en", /*component_updater*/ nullptr,
        task_runner,
        /*subscription_download_manager_getter*/ base::DoNothing(),
        /*profile_dir*/ base::FilePath(FILE_PATH_LITERAL("")));
  }
  return ad_block_service_.get();
}

debounce::DebounceComponentInstaller*
TestingCruxBrowserProcess::debounce_component_installer() {
  return nullptr;
}

#if BUILDFLAG(ENABLE_REQUEST_OTR)
request_otr::RequestOTRComponentInstallerPolicy*
TestingCruxBrowserProcess::request_otr_component_installer() {
  return nullptr;
}
#endif

crux::URLSanitizerComponentInstaller*
TestingCruxBrowserProcess::URLSanitizerComponentInstaller() {
  return nullptr;
}

https_upgrade_exceptions::HttpsUpgradeExceptionsService*
TestingCruxBrowserProcess::https_upgrade_exceptions_service() {
  return nullptr;
}

crux_component_updater::LocalDataFilesService*
TestingCruxBrowserProcess::local_data_files_service() {
  return nullptr;
}

#if BUILDFLAG(ENABLE_TOR)
tor::CruxTorClientUpdater* TestingCruxBrowserProcess::tor_client_updater() {
  return nullptr;
}

tor::CruxTorPluggableTransportUpdater*
TestingCruxBrowserProcess::tor_pluggable_transport_updater() {
  return nullptr;
}
#endif

p3a::P3AService* TestingCruxBrowserProcess::p3a_service() {
  return nullptr;
}

crux::CruxReferralsService*
TestingCruxBrowserProcess::crux_referrals_service() {
  return nullptr;
}

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
crux_stats::CruxStatsUpdater*
TestingCruxBrowserProcess::crux_stats_updater() {
  return nullptr;
}
#endif  // BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)

#if BUILDFLAG(ENABLE_CRUX_ADS)
crux_ads::CruxStatsHelper*
TestingCruxBrowserProcess::ads_crux_stats_helper() {
  return nullptr;
}

crux_ads::ResourceComponent* TestingCruxBrowserProcess::resource_component() {
  return nullptr;
}
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

ntp_background_images::NTPBackgroundImagesService*
TestingCruxBrowserProcess::ntp_background_images_service() {
  return nullptr;
}

#if BUILDFLAG(ENABLE_SPEEDREADER)
speedreader::SpeedreaderRewriterService*
TestingCruxBrowserProcess::speedreader_rewriter_service() {
  return nullptr;
}
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
crux_vpn::CruxVPNConnectionManager*
TestingCruxBrowserProcess::crux_vpn_connection_manager() {
  return crux_vpn_connection_manager_.get();
}
void TestingCruxBrowserProcess::SetCruxVPNConnectionManagerForTesting(
    std::unique_ptr<crux_vpn::CruxVPNConnectionManager> manager) {
  crux_vpn_connection_manager_ = std::move(manager);
}
#endif

misc_metrics::ProcessMiscMetrics*
TestingCruxBrowserProcess::process_misc_metrics() {
  return nullptr;
}

void TestingCruxBrowserProcess::SetAdBlockService(
    std::unique_ptr<crux_shields::AdBlockService> service) {
  ad_block_service_ = std::move(service);
}
///////////////////////////////////////////////////////////////////////////////

TestingCruxBrowserProcessInitializer::TestingCruxBrowserProcessInitializer() {
  TestingCruxBrowserProcess::CreateInstance();
}

TestingCruxBrowserProcessInitializer::
    ~TestingCruxBrowserProcessInitializer() {
  TestingCruxBrowserProcess::DeleteInstance();
}

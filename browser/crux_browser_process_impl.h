/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_CRUX_BROWSER_PROCESS_IMPL_H_
#define CRUX_BROWSER_CRUX_BROWSER_PROCESS_IMPL_H_

#include <memory>

#include "base/memory/scoped_refptr.h"
#include "base/sequence_checker.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_ads/buildflags/buildflags.h"
#include "crux/components/crux_component_updater/browser/crux_component.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/crux_tor_pluggable_transport_updater.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/url_sanitizer/core/browser/url_sanitizer_component_installer.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process_impl.h"
#include "extensions/buildflags/buildflags.h"

namespace crux {
class CruxReferralsService;
}  // namespace crux

namespace crux_component_updater {
class LocalDataFilesService;
}  // namespace crux_component_updater

namespace crux_shields {
class AdBlockService;
}  // namespace crux_shields

namespace https_upgrade_exceptions {
class HttpsUpgradeExceptionsService;
}  // namespace https_upgrade_exceptions

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
namespace crux_stats {
class CruxStatsUpdater;
}  // namespace crux_stats
#endif

namespace debounce {
class DebounceComponentInstaller;
}  // namespace debounce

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
class HistogramsCruxizer;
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

namespace ai_chat {
#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
class AIChatAgentProfileManager;
#endif
}  // namespace ai_chat

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID)
class DayZeroBrowserUIExptManager;
#endif

class CruxBrowserProcessImpl : public CruxBrowserProcess,
                                public BrowserProcessImpl {
 public:
  explicit CruxBrowserProcessImpl(StartupData* startup_data);
  CruxBrowserProcessImpl(const CruxBrowserProcessImpl&) = delete;
  CruxBrowserProcessImpl& operator=(const CruxBrowserProcessImpl&) = delete;
  ~CruxBrowserProcessImpl() override;

  // BrowserProcess implementation.

  ProfileManager* profile_manager() override;
  NotificationPlatformBridge* notification_platform_bridge() override;

  // CruxBrowserProcess implementation.

  void StartCruxServices() override;
  crux_shields::AdBlockService* ad_block_service() override;
  https_upgrade_exceptions::HttpsUpgradeExceptionsService*
  https_upgrade_exceptions_service() override;
  debounce::DebounceComponentInstaller* debounce_component_installer() override;
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  request_otr::RequestOTRComponentInstallerPolicy*
  request_otr_component_installer() override;
#endif
  crux::URLSanitizerComponentInstaller* URLSanitizerComponentInstaller()
      override;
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
#endif
  misc_metrics::ProcessMiscMetrics* process_misc_metrics() override;

 private:
  // BrowserProcessImpl overrides:
  void Init() override;
  void PreMainMessageLoopRun() override;
#if !BUILDFLAG(IS_ANDROID)
  void StartTearDown() override;
  void PostDestroyThreads() override;
#endif

  void CreateProfileManager();

#if BUILDFLAG(ENABLE_TOR)
  void OnTorEnabledChanged();
#endif

  void InitCruxStatsHelper();

#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
  void CreateAIChatAgentProfileManager();
#endif

  crux_component_updater::CruxComponent::Delegate*
  crux_component_updater_delegate();

  // Sequence checker must stay on top to avoid UaF issues when data members use
  // `g_browser_process->profile_manager()`.
  SEQUENCE_CHECKER(sequence_checker_);

  // local_data_files_service_ should always be first because it needs
  // to be destroyed last
  std::unique_ptr<crux_component_updater::LocalDataFilesService>
      local_data_files_service_;
  std::unique_ptr<crux_component_updater::CruxComponent::Delegate>
      crux_component_updater_delegate_;
  std::unique_ptr<crux_shields::AdBlockService> ad_block_service_;
  std::unique_ptr<https_upgrade_exceptions::HttpsUpgradeExceptionsService>
      https_upgrade_exceptions_service_;
  std::unique_ptr<debounce::DebounceComponentInstaller>
      debounce_component_installer_;
#if BUILDFLAG(ENABLE_REQUEST_OTR)
  std::unique_ptr<request_otr::RequestOTRComponentInstallerPolicy>
      request_otr_component_installer_;
#endif
  std::unique_ptr<crux::URLSanitizerComponentInstaller>
      url_sanitizer_component_installer_;
#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  std::unique_ptr<crux_stats::CruxStatsUpdater> crux_stats_updater_;
#endif
  std::unique_ptr<crux::CruxReferralsService> crux_referrals_service_;
#if BUILDFLAG(ENABLE_TOR)
  std::unique_ptr<tor::CruxTorClientUpdater> tor_client_updater_;
  std::unique_ptr<tor::CruxTorPluggableTransportUpdater>
      tor_pluggable_transport_updater_;
#endif
  scoped_refptr<p3a::P3AService> p3a_service_;
  scoped_refptr<p3a::HistogramsCruxizer> histogram_cruxizer_;
  std::unique_ptr<ntp_background_images::NTPBackgroundImagesService>
      ntp_background_images_service_;

#if BUILDFLAG(ENABLE_CRUX_ADS)
  std::unique_ptr<crux_ads::ResourceComponent> resource_component_;
  std::unique_ptr<crux_ads::CruxStatsHelper> crux_stats_helper_;
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_SPEEDREADER)
  std::unique_ptr<speedreader::SpeedreaderRewriterService>
      speedreader_rewriter_service_;
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN_V1)
  std::unique_ptr<crux_vpn::CruxVPNConnectionManager>
      crux_vpn_connection_manager_;
#endif

  std::unique_ptr<misc_metrics::ProcessMiscMetrics> process_misc_metrics_;

#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID)
  std::unique_ptr<DayZeroBrowserUIExptManager>
      day_zero_browser_ui_expt_manager_;
#endif

#if BUILDFLAG(ENABLE_CRUX_AI_CHAT_AGENT_PROFILE)
  std::unique_ptr<ai_chat::AIChatAgentProfileManager>
      ai_chat_agent_profile_manager_;
#endif
};

#endif  // CRUX_BROWSER_CRUX_BROWSER_PROCESS_IMPL_H_

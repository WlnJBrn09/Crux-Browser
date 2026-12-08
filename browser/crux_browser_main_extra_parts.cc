/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_browser_main_extra_parts.h"

#include "base/metrics/histogram_macros.h"
#include "crux/browser/crux_browser_process_impl.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/misc_metrics/uptime_monitor_impl.h"
#include "crux/components/crux_shields/core/browser/crux_shields_p3a.h"
#include "crux/components/p3a/p3a_service.h"
#include "components/metrics/metrics_pref_names.h"
#include "components/prefs/pref_service.h"
#include "services/network/public/cpp/shared_url_loader_factory.h"

#if BUILDFLAG(IS_LINUX)
#include "crux/browser/ui/crux_fonts/crux_fonts_linux.h"
#include "crux/browser/ui/crux_system_theme/system_theme_watcher.h"
#endif

#if BUILDFLAG(IS_LINUX) && BUILDFLAG(IS_OZONE)
#include "crux/browser/ui/crux_mouse/crux_mouse_controller.h"
#endif

#if !BUILDFLAG(IS_ANDROID)
#include "crux/browser/importer/crux_importer_p3a.h"
#include "crux/browser/p3a/p3a_core_metrics.h"
#include "crux/browser/ui/webui/new_tab_page/crux_new_tab_message_handler.h"
#include "chrome/browser/first_run/first_run.h"
#endif  // !BUILDFLAG(IS_ANDROID)

#if BUILDFLAG(ENABLE_CRUX_ADS)
#include "crux/browser/crux_ads/analytics/p3a/crux_stats_helper.h"
#endif

namespace {

// Records default values for some histograms because we want these stats to be
// uploaded anyways. Corresponding components will write new values according
// to their usage scenarios.
//
// For profile specific values, see browser/profiles/profile_util.cc
void RecordInitialP3AValues() {
#if !BUILDFLAG(IS_ANDROID)
  if (first_run::IsChromeFirstRun()) {
    RecordImporterP3A(user_data_importer::ImporterType::TYPE_UNKNOWN);
  }

  CruxNewTabMessageHandler::RecordInitialP3AValues(
      g_browser_process->local_state());
#endif  // !BUILDFLAG(IS_ANDROID)

  crux_shields::MaybeRecordShieldsUsageP3A(crux_shields::kNeverClicked,
                                            g_browser_process->local_state());

  // Record crash reporting status stats.
  const bool crash_reports_enabled =
      g_browser_process->local_state()->GetBoolean(
          metrics::prefs::kMetricsReportingEnabled);
  UMA_HISTOGRAM_BOOLEAN("Crux.Core.CrashReportsEnabled",
                        crash_reports_enabled);
}

}  // namespace

CruxBrowserMainExtraParts::CruxBrowserMainExtraParts() = default;

CruxBrowserMainExtraParts::~CruxBrowserMainExtraParts() = default;

void CruxBrowserMainExtraParts::PreEarlyInitialization() {
#if BUILDFLAG(IS_LINUX)
  crux_fonts::RegisterBundledFonts();
  // Before any window paints, while blocking is still allowed.
  crux::LoadSystemPaletteAtStartup();
#endif
}

void CruxBrowserMainExtraParts::PreProfileInit() {
#if BUILDFLAG(ENABLE_CRUX_ADS)
  // Initialize ads stats helper
  g_crux_browser_process->ads_crux_stats_helper();
#endif  // BUILDFLAG(ENABLE_CRUX_ADS)

#if BUILDFLAG(ENABLE_CRUX_STATS_UPDATER)
  // Early initialize crux stats
  g_crux_browser_process->crux_stats_updater();
#endif
}

void CruxBrowserMainExtraParts::PostBrowserStart() {
  g_crux_browser_process->StartCruxServices();
#if BUILDFLAG(IS_LINUX)
  system_theme_watcher_ = std::make_unique<crux::SystemThemeWatcher>();
#endif
#if BUILDFLAG(IS_LINUX) && BUILDFLAG(IS_OZONE)
  crux_mouse_controller_ =
      std::make_unique<crux_mouse::CruxMouseController>();
#endif
}

void CruxBrowserMainExtraParts::PostMainMessageLoopRun() {
#if BUILDFLAG(IS_LINUX)
  system_theme_watcher_.reset();
#endif
#if BUILDFLAG(IS_LINUX) && BUILDFLAG(IS_OZONE)
  crux_mouse_controller_.reset();
#endif
}

void CruxBrowserMainExtraParts::PreMainMessageLoopRun() {
  // Disabled on mobile platforms, see for instance issues/6176
  if (g_crux_browser_process->p3a_service() != nullptr) {
    // TODO(iefremov): Maybe find a better place for this initialization.
    g_crux_browser_process->p3a_service()->Init(
        g_browser_process->shared_url_loader_factory(),
        g_browser_process->component_updater());
  }

  RecordInitialP3AValues();

  // The code below is not supported on android.
#if !BUILDFLAG(IS_ANDROID)
  crux::CruxWindowTracker::CreateInstance(g_browser_process->local_state());
#endif  // !BUILDFLAG(IS_ANDROID)
  g_crux_browser_process->process_misc_metrics()->uptime_monitor()->Init();
}

void CruxBrowserMainExtraParts::PostDestroyThreads() {
#if !BUILDFLAG(IS_ANDROID)
  // Based on chrome/browser/metrics/chrome_browser_main_extra_parts_metrics.cc
  // The instance needs to delete itself as it uses BrowserCollection observer
  // and the collection will go out of scope with the browser process.
  if (crux::CruxWindowTracker::HasInstance()) {
    crux::CruxWindowTracker::ClearInstance();
  }
#endif  // !BUILDFLAG(IS_ANDROID)
}

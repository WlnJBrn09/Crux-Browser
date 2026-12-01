/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/metrics/metrics_reporting_util.h"

#include <utility>

#include "base/notreached.h"
#include "crux/browser/metrics/crux_metrics_service_accessor.h"
#include "crux/browser/metrics/buildflags/buildflags.h"
#include "crux/components/crux_origin/buildflags/buildflags.h"
#include "crux/components/constants/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/metrics/metrics_reporting_state.h"
#include "chrome/common/channel_info.h"
#include "components/prefs/pref_service.h"
#include "components/version_info/channel.h"

bool GetDefaultPrefValueForMetricsReporting() {
#if BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
  return false;
#else
  auto channel = chrome::GetChannel();
  switch (channel) {
    case version_info::Channel::STABLE:
      return false;
    case version_info::Channel::BETA:    // fall through
    case version_info::Channel::DEV:     // fall through
    case version_info::Channel::CANARY:
      return true;
    case version_info::Channel::UNKNOWN:
      return false;
  }
  NOTREACHED() << "Unexpected value for channel: "
               << std::to_underlying(channel);
#endif  // BUILDFLAG(IS_CRUX_ORIGIN_BRANDED)
}

bool ShouldShowCrashReportPermissionAskDialog() {
#if BUILDFLAG(ENABLE_CRASH_DIALOG)
  PrefService* local_prefs = g_browser_process->local_state();
  if (local_prefs->GetBoolean(kDontAskForCrashReporting)) {
    return false;
  }

  if (metrics::IsMetricsReportingPolicyManaged()) {
    return false;
  }

  if (CruxMetricsServiceAccessor::IsMetricsAndCrashReportingEnabled()) {
    return false;
  }

  return true;
#else
  return false;
#endif
}

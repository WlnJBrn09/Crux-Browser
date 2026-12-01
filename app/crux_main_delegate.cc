/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/app/crux_main_delegate.h"

#include <memory>
#include <optional>
#include <string>

#include "base/base_switches.h"
#include "base/lazy_instance.h"
#include "base/path_service.h"
#include "base/strings/strcat.h"
#include "base/time/time.h"
#include "crux/browser/crux_content_browser_client.h"
#include "crux/common/resource_bundle_helper.h"
#include "crux/components/crux_component_updater/browser/features.h"
#include "crux/components/crux_component_updater/browser/switches.h"
#include "crux/components/crux_sync/buildflags.h"
#include "crux/components/constants/crux_switches.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/update_client/buildflags.h"
#include "crux/components/variations/command_line_utils.h"
#include "crux/renderer/crux_content_renderer_client.h"
#include "crux/utility/crux_content_utility_client.h"
#include "build/build_config.h"
#include "chrome/app/chrome_main_delegate.h"
#include "chrome/common/chrome_features.h"
#include "chrome/common/chrome_paths.h"
#include "chrome/common/chrome_paths_internal.h"
#include "chrome/common/chrome_switches.h"
#include "components/component_updater/component_updater_switches.h"
#include "components/embedder_support/switches.h"
#include "components/sync/base/command_line_switches.h"
#include "components/web_distiller/core/web_distiller_switches.h"
#include "google_apis/gaia/gaia_switches.h"
#include "services/network/public/cpp/is_potentially_trustworthy.h"

#if BUILDFLAG(IS_LINUX)
#include "base/linux_util.h"
#endif

#if BUILDFLAG(IS_ANDROID)
#include "components/signin/public/base/account_consistency_method.h"
#endif
namespace {

constexpr char kCruxOriginTrialsPublicKey[] =
    "bYUKPJoPnCxeNvu72j4EmPuK7tr1PAC7SHh8ld9Mw3E=,"
    "fMS4mpO6buLQ/QMd+zJmxzty/VQ6B1EUZqoCU04zoRU=";

constexpr char kDummyUrl[] = "https://no-thanks.invalid";

std::string GetUpdateURLHost() {
  const base::CommandLine& command_line =
      *base::CommandLine::ForCurrentProcess();
  if (!command_line.HasSwitch(crux_component_updater::kUseGoUpdateDev) &&
      !base::FeatureList::IsEnabled(
          crux_component_updater::kUseDevUpdaterUrl)) {
    return BUILDFLAG(UPDATER_PROD_ENDPOINT);
  }
  return BUILDFLAG(UPDATER_DEV_ENDPOINT);
}

}  // namespace

#if !defined(CHROME_MULTIPLE_DLL_BROWSER)
base::LazyInstance<CruxContentRendererClient>::DestructorAtExit
    g_crux_content_renderer_client = LAZY_INSTANCE_INITIALIZER;
base::LazyInstance<CruxContentUtilityClient>::DestructorAtExit
    g_crux_content_utility_client = LAZY_INSTANCE_INITIALIZER;
#endif
#if !defined(CHROME_MULTIPLE_DLL_CHILD)
base::LazyInstance<CruxContentBrowserClient>::DestructorAtExit
    g_crux_content_browser_client = LAZY_INSTANCE_INITIALIZER;
#endif

#if BUILDFLAG(IS_ANDROID)
CruxMainDelegate::CruxMainDelegate() : ChromeMainDelegate() {}
#endif

CruxMainDelegate::CruxMainDelegate(const StartupTimestamps& timestamps)
    : ChromeMainDelegate(timestamps) {}

CruxMainDelegate::~CruxMainDelegate() {}

content::ContentBrowserClient* CruxMainDelegate::CreateContentBrowserClient() {
#if defined(CHROME_MULTIPLE_DLL_CHILD)
  return NULL;
#else
  if (chrome_content_browser_client_ == nullptr) {
    chrome_content_browser_client_ =
        std::make_unique<CruxContentBrowserClient>();
  }
  return chrome_content_browser_client_.get();
#endif
}

content::ContentRendererClient*
CruxMainDelegate::CreateContentRendererClient() {
#if defined(CHROME_MULTIPLE_DLL_BROWSER)
  return NULL;
#else
  return g_crux_content_renderer_client.Pointer();
#endif
}

content::ContentUtilityClient* CruxMainDelegate::CreateContentUtilityClient() {
#if defined(CHROME_MULTIPLE_DLL_BROWSER)
  return NULL;
#else
  return g_crux_content_utility_client.Pointer();
#endif
}

// static
void CruxMainDelegate::AppendCommandLineOptions() {
  auto* command_line = base::CommandLine::ForCurrentProcess();
  command_line->AppendSwitch(switches::kDisableDomainReliability);
  command_line->AppendSwitch(switches::kEnableWebDistiller);
  command_line->AppendSwitch(switches::kEnableDistillabilityService);

  if (!base::CommandLine::ForCurrentProcess()->HasSwitch(
          embedder_support::kOriginTrialPublicKey)) {
    command_line->AppendSwitchASCII(embedder_support::kOriginTrialPublicKey,
                                    kCruxOriginTrialsPublicKey);
  }

  command_line->AppendSwitchASCII(switches::kLsoUrl, kDummyUrl);

  variations::AppendCruxCommandLineOptions(*command_line);
}

std::optional<int> CruxMainDelegate::BasicStartupComplete() {
  CruxMainDelegate::AppendCommandLineOptions();
  return ChromeMainDelegate::BasicStartupComplete();
}

void CruxMainDelegate::PreSandboxStartup() {
  ChromeMainDelegate::PreSandboxStartup();
#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC)
  // Setup NativeMessagingHosts to point to the default Chrome locations
  // because that's where native apps will create them
  base::FilePath chrome_user_data_dir;
  base::FilePath native_messaging_dir;
#if BUILDFLAG(IS_MAC)
  base::PathService::Get(base::DIR_APP_DATA, &chrome_user_data_dir);
  chrome_user_data_dir = chrome_user_data_dir.Append("Google/Chrome");
  native_messaging_dir = base::FilePath(
      FILE_PATH_LITERAL("/Library/Google/Chrome/NativeMessagingHosts"));
#else
  chrome::GetDefaultUserDataDirectory(&chrome_user_data_dir);
  native_messaging_dir = base::FilePath(
      FILE_PATH_LITERAL("/etc/opt/chrome/native-messaging-hosts"));
#endif  // BUILDFLAG(IS_MAC)
  base::PathService::OverrideAndCreateIfNeeded(
      chrome::DIR_USER_NATIVE_MESSAGING,
      chrome_user_data_dir.Append(FILE_PATH_LITERAL("NativeMessagingHosts")),
      false, true);
  base::PathService::OverrideAndCreateIfNeeded(
      chrome::DIR_NATIVE_MESSAGING, native_messaging_dir, false, true);
#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC)

#if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC)
  base::PathService::OverrideAndCreateIfNeeded(
      chrome::DIR_POLICY_FILES,
      base::FilePath(FILE_PATH_LITERAL("/etc/crux/policies")), true, false);
#endif

#if BUILDFLAG(IS_LINUX)
  // Ensure we have read the Linux distro before the process is sandboxed.
  // Required for choosing the appropriate anti-fingerprinting font allowlist.
  base::GetLinuxDistro();
#endif

  if (crux::SubprocessNeedsResourceBundle()) {
    crux::InitializeResourceBundle();
  }
}

std::optional<int> CruxMainDelegate::PostEarlyInitialization(
    ChromeMainDelegate::InvokedIn invoked_in) {
  auto result = ChromeMainDelegate::PostEarlyInitialization(invoked_in);
  if (result.has_value()) {
    // An exit code is set. Stop initialization.
    return result;
  }

  auto* command_line = base::CommandLine::ForCurrentProcess();
  std::string update_url = GetUpdateURLHost();
  if (!update_url.empty()) {
    std::string current_value;
    if (command_line->HasSwitch(switches::kComponentUpdater)) {
      current_value =
          command_line->GetSwitchValueASCII(switches::kComponentUpdater);
      command_line->RemoveSwitch(switches::kComponentUpdater);
    }
    if (!current_value.empty()) {
      current_value += ',';
    }

    command_line->AppendSwitchASCII(
        switches::kComponentUpdater,
        base::StrCat({current_value, "url-source=", update_url}));
  }

  // For Self-host sync service URL
  if (command_line->HasSwitch(syncer::kSyncServiceURL)) {
    GURL sync_service_url =
        GURL(command_line->GetSwitchValueASCII(syncer::kSyncServiceURL));
    // We validate the URL to ensure it meets security requirements:
    // 1. The URL must be valid
    // 2. The URL must use HTTPS (or be otherwise potentially trustworthy like
    // localhost) If the URL doesn't meet these requirements, we remove the
    // switch and use the default sync URL
    if (!sync_service_url.is_valid() ||
        !sync_service_url.SchemeIsHTTPOrHTTPS() ||
        !network::IsOriginPotentiallyTrustworthy(
            url::Origin::Create(sync_service_url))) {
      command_line->RemoveSwitch(syncer::kSyncServiceURL);
      LOG(WARNING) << "Provided sync service URL is invalid or insecure; "
                      "falling back to the default Crux-hosted Sync server.";
    }
  }

  return result;
}

/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include <string>
#include <string_view>

#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/shields_settings.mojom-shared.h"
#include "crux/components/crux_user_agent/browser/crux_user_agent_exceptions.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/web_contents.h"

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "base/feature_list.h"
#include "crux/components/containers/content/browser/storage_partition_utils.h"
#include "crux/components/containers/core/common/features.h"
#endif

#include <chrome/browser/content_settings/content_settings_manager_delegate.cc>

namespace {

bool IsJsBlockingEnforced(content::BrowserContext* browser_context,
                          const GURL& url) {
  Profile* profile = Profile::FromBrowserContext(browser_context);
  auto* settings_service =
      CruxShieldsSettingsServiceFactory::GetForProfile(profile);
  if (!settings_service) {
    return false;
  }

  return settings_service->IsJsBlockingEnforced(url);
}

crux_shields::mojom::ShieldsSettingsPtr GetCruxShieldsSettingsOnUI(
    const content::GlobalRenderFrameHostToken& frame_token) {
  content::RenderFrameHost* rfh =
      content::RenderFrameHost::FromFrameToken(frame_token);
  if (!rfh) {
    return crux_shields::mojom::ShieldsSettings::New();
  }
  content::RenderFrameHost* top_frame_rfh = rfh->GetOutermostMainFrame();
  if (!top_frame_rfh) {
    return crux_shields::mojom::ShieldsSettings::New();
  }

  const GURL& top_frame_url = top_frame_rfh->GetLastCommittedURL();

  content::BrowserContext* browser_context = rfh->GetBrowserContext();
  const crux_shields::mojom::FarblingLevel farbling_level =
      crux_shields::GetFarblingLevel(
          HostContentSettingsMapFactory::GetForProfile(browser_context),
          top_frame_url);
  std::string additional_entropy;
#if BUILDFLAG(ENABLE_CONTAINERS)
  if (base::FeatureList::IsEnabled(containers::features::kContainers)) {
    if (content::WebContents* web_contents =
            content::WebContents::FromRenderFrameHost(top_frame_rfh)) {
      additional_entropy =
          containers::GetContainerIdForWebContents(web_contents);
    }
  }
#endif
  auto* shields_settings_service =
      CruxShieldsSettingsServiceFactory::GetForProfile(
          Profile::FromBrowserContext(browser_context));
  const base::Token farbling_token =
      farbling_level != crux_shields::mojom::FarblingLevel::OFF &&
              shields_settings_service
          ? shields_settings_service->GetFarblingToken(
                top_frame_url, base::as_byte_span(additional_entropy))
          : base::Token();
  PrefService* pref_service = user_prefs::UserPrefs::Get(browser_context);

  return crux_shields::mojom::ShieldsSettings::New(
      farbling_level, farbling_token, std::vector<std::string>(),
      crux_shields::IsReduceLanguageEnabledForProfile(pref_service),
      IsJsBlockingEnforced(browser_context, top_frame_url),
      crux_user_agent::ShouldHideCruxBrand(top_frame_url));
}

}  // namespace

void ContentSettingsManagerDelegate::GetCruxShieldsSettings(
    const content::GlobalRenderFrameHostToken& frame_token,
    content_settings::mojom::ContentSettingsManager::
        GetCruxShieldsSettingsCallback callback) {
  content::GetUIThreadTaskRunner({})->PostTaskAndReplyWithResult(
      FROM_HERE, base::BindOnce(&GetCruxShieldsSettingsOnUI, frame_token),
      std::move(callback));
}

/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/renderer/worker_content_settings_client.h"

#include <optional>

#include "base/check.h"
#include "base/debug/crash_logging.h"
#include "base/debug/dump_without_crashing.h"
#include "base/logging.h"
#include "crux/components/crux_shields/core/common/crux_shield_utils.h"
#include "crux/components/content_settings/renderer/crux_content_settings_agent_impl.h"
#include "components/content_settings/renderer/content_settings_agent_impl.h"
#include "net/base/features.h"
#include "net/base/registry_controlled_domains/registry_controlled_domain.h"

#define WorkerContentSettingsClient WorkerContentSettingsClient_ChromiumImpl

#include <chrome/renderer/worker_content_settings_client.cc>

#undef WorkerContentSettingsClient

WorkerContentSettingsClient_CruxImpl::WorkerContentSettingsClient_CruxImpl(
    content::RenderFrame* render_frame)
    : WorkerContentSettingsClient_ChromiumImpl(render_frame) {}

WorkerContentSettingsClient_CruxImpl::
    ~WorkerContentSettingsClient_CruxImpl() = default;

WorkerContentSettingsClient_CruxImpl::WorkerContentSettingsClient_CruxImpl(
    const WorkerContentSettingsClient_CruxImpl& other)
    : WorkerContentSettingsClient_ChromiumImpl(other) {
  if (other.shields_settings_) {
    shields_settings_ = other.shields_settings_->Clone();
  }
}

std::unique_ptr<blink::WebContentSettingsClient>
WorkerContentSettingsClient_CruxImpl::Clone() {
  return base::WrapUnique(new WorkerContentSettingsClient_CruxImpl(*this));
}

crux_shields::mojom::ShieldsSettingsPtr
WorkerContentSettingsClient_CruxImpl::GetCruxShieldsSettings(
    ContentSettingsType webcompat_settings_type) {
  const GURL& primary_url = top_frame_origin_.GetURL();
  if (!primary_url.SchemeIsHTTPOrHTTPS()) {
    return crux_shields::mojom::ShieldsSettings::New();
  }

  EnsureShieldsSettings();

  crux_shields::mojom::FarblingLevel farbling_level =
      shields_settings_ ? shields_settings_->farbling_level
                        : crux_shields::mojom::FarblingLevel::OFF;
  if (content_setting_rules_ && shields_settings_ &&
      shields_settings_->farbling_level !=
          crux_shields::mojom::FarblingLevel::OFF &&
      webcompat_settings_type != ContentSettingsType::CRUX_WEBCOMPAT_NONE) {
    auto webcompat_setting =
        crux_shields::GetCruxWebcompatContentSettingFromRules(
            content_setting_rules_->webcompat_rules, primary_url,
            webcompat_settings_type);
    if (webcompat_setting == CONTENT_SETTING_ALLOW) {
      farbling_level = crux_shields::mojom::FarblingLevel::OFF;
    }
  }

  DVLOG(1) << "farbling_level=" << farbling_level << " @ " << primary_url;
  if (shields_settings_) {
    auto shields_settings = shields_settings_.Clone();
    shields_settings->farbling_level = farbling_level;
    return shields_settings;
  } else {
    // This should not happen now, but send dumps for now if that's the case in
    // some scenario.
    DCHECK(!HasContentSettingsRules());
    // Trigger a crash in DCHECK-enabled builds.
    DCHECK(false);
    // Add top frame and current frame origins to the crash dump.
    SCOPED_CRASH_KEY_STRING64("CruxShieldsSettings", "top_frame_origin",
                              top_frame_origin_.GetDebugString(false));
    SCOPED_CRASH_KEY_STRING64("CruxShieldsSettings", "frame_origin",
                              document_origin_.GetDebugString(false));
    SCOPED_CRASH_KEY_BOOL("CruxShieldsSettings", "has_cs_rules",
                          HasContentSettingsRules());
    base::debug::DumpWithoutCrashing();
    return crux_shields::mojom::ShieldsSettings::New(
        farbling_level, base::Token(), std::vector<std::string>(), false, false,
        false);
  }
}

blink::WebSecurityOrigin
WorkerContentSettingsClient_CruxImpl::GetEphemeralStorageOriginSync() {
  if (is_unique_origin_) {
    return {};
  }

  // If first party ephemeral storage is enabled, we should always ask the
  // browser if a worker should use ephemeral storage or not.
  if (!base::FeatureList::IsEnabled(
          net::features::kCruxFirstPartyEphemeralStorage) &&
      net::registry_controlled_domains::SameDomainOrHost(
          top_frame_origin_, document_origin_,
          net::registry_controlled_domains::INCLUDE_PRIVATE_REGISTRIES)) {
    return {};
  }

  EnsureContentSettingsManager();

  std::optional<url::Origin> optional_ephemeral_storage_origin;
  content_settings_manager_->AllowEphemeralStorageAccess(
      frame_token_, document_origin_, site_for_cookies_, top_frame_origin_,
      &optional_ephemeral_storage_origin);
  // Don't cache the value intentionally as other
  // WorkerContentSettingsClient_CruxImpl methods do.
  return blink::WebSecurityOrigin(
      optional_ephemeral_storage_origin
          ? blink::WebSecurityOrigin(*optional_ephemeral_storage_origin)
          : blink::WebSecurityOrigin());
}

void WorkerContentSettingsClient_CruxImpl::EnsureShieldsSettings() {
  if (!shields_settings_) {
    EnsureContentSettingsManager();

    if (!content_settings_manager_->GetCruxShieldsSettings(
            frame_token_, &shields_settings_)) {
      shields_settings_ = crux_shields::mojom::ShieldsSettings::New();
    }
  }
}

bool WorkerContentSettingsClient_CruxImpl::HasContentSettingsRules() const {
  return content_setting_rules_.get();
}

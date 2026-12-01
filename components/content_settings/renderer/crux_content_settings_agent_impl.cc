/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/components/content_settings/renderer/crux_content_settings_agent_impl.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/check.h"
#include "base/debug/crash_logging.h"
#include "base/debug/dump_without_crashing.h"
#include "base/feature_list.h"
#include "base/logging.h"
#include "base/strings/utf_string_conversions.h"
#include "crux/components/crux_shields/core/common/crux_shield_utils.h"
#include "crux/components/crux_shields/core/common/crux_shields_settings_values.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "components/content_settings/core/common/content_settings_pattern.h"
#include "content/public/common/url_constants.h"
#include "content/public/renderer/render_frame.h"
#include "net/base/features.h"
#include "net/base/registry_controlled_domains/registry_controlled_domain.h"
#include "third_party/blink/public/common/associated_interfaces/associated_interface_provider.h"
#include "third_party/blink/public/common/associated_interfaces/associated_interface_registry.h"
#include "third_party/blink/public/platform/web_url.h"
#include "third_party/blink/public/web/web_document.h"
#include "third_party/blink/public/web/web_frame.h"
#include "third_party/blink/public/web/web_local_frame.h"
#include "url/origin.h"
#include "url/url_constants.h"

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#endif

namespace content_settings {
namespace {

constexpr char kJavascriptExtension[] = ".js";

blink::WebSecurityOrigin GetFrameSecurityOrigin(blink::WebFrame* frame) {
  if (!frame) {
    return blink::WebSecurityOrigin();
  }
  return frame->GetSecurityOrigin();
}

bool IsFrameWithOpaqueOrigin(blink::WebFrame* frame) {
  // Storage access is keyed off the top origin and the frame's origin.
  // It will be denied any opaque origins so have this method to return early
  // instead of making a Sync IPC call.
  const auto frame_origin = GetFrameSecurityOrigin(frame);
  if (frame_origin.IsNull()) {
    return false;
  }
  if (frame_origin.IsOpaque()) {
    return true;
  }
  const auto top_frame_origin = GetFrameSecurityOrigin(frame->Top());
  if (top_frame_origin.IsNull()) {
    return false;
  }
  return top_frame_origin.IsOpaque();
}

GURL GetTopFrameOriginAsURL(const blink::WebFrame* frame) {
  if (!frame) {
    return GURL();
  }
  const auto top_frame_origin = GetFrameSecurityOrigin(frame->Top());
  if (top_frame_origin.IsNull()) {
    return GURL();
  }
  const url::Origin origin(top_frame_origin);
  return origin.opaque() ? origin.GetTupleOrPrecursorTupleIfOpaque().GetURL()
                         : origin.GetURL();
}

bool IsCruxShieldsDown(const GURL& primary_url,
                        const GURL& secondary_url,
                        const ContentSettingsForOneType& rules) {
  ContentSetting setting = CONTENT_SETTING_DEFAULT;

  for (const auto& rule : rules) {
    if (rule.primary_pattern.Matches(primary_url) &&
        rule.secondary_pattern.Matches(secondary_url)) {
      setting = rule.GetContentSetting();
      break;
    }
  }

  return setting == CONTENT_SETTING_BLOCK;
}

// Skips everything except main frame domain and javascript urls.
bool ShouldSkipResource(const GURL& resource_url) {
  return (resource_url.path().empty() ||
          ((resource_url.path().size() > 1) &&
           !resource_url.path().ends_with(kJavascriptExtension)));
}

}  // namespace

CruxContentSettingsAgentImpl::CruxContentSettingsAgentImpl(
    content::RenderFrame* render_frame,
    std::unique_ptr<Delegate> delegate)
    : ContentSettingsAgentImpl(render_frame, std::move(delegate)) {
  render_frame->GetAssociatedInterfaceRegistry()
      ->AddInterface<crux_shields::mojom::CruxShields>(base::BindRepeating(
          &CruxContentSettingsAgentImpl::BindCruxShieldsReceiver,
          base::Unretained(this)));
}

CruxContentSettingsAgentImpl::~CruxContentSettingsAgentImpl() = default;

bool CruxContentSettingsAgentImpl::IsScriptTemporarilyAllowed(
    const GURL& script_url) {
  // Check if scripts from this origin are temporarily allowed or not.
  // Also matches the full script URL to support data URL cases which we use
  // the full URL to allow it.
  if (!shields_settings_) {
    return false;
  }
  bool allow =
      std::ranges::contains(shields_settings_->origins_to_allow_scripts,
                            url::Origin::Create(script_url).Serialize()) ||
      std::ranges::contains(shields_settings_->origins_to_allow_scripts,
                            script_url.spec());
  if (!allow) {
    // Also check rules in the main frame, because this frame rules may be out
    // of sync.
    content::RenderFrame* main_frame = render_frame()->GetMainRenderFrame();
    if (main_frame && main_frame != render_frame()) {
      allow = static_cast<CruxContentSettingsAgentImpl*>(
                  ContentSettingsAgentImpl::Get(main_frame))
                  ->IsScriptTemporarilyAllowed(script_url);
    }
  }
  return allow;
}

bool CruxContentSettingsAgentImpl::IsReduceLanguageEnabled() {
  if (!shields_settings_) {
    return false;
  }
  return shields_settings_->reduce_language;
}

bool CruxContentSettingsAgentImpl::
    AllowHidRequestDeviceWithoutTransientActivation() {
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  // Calls to `navigator.hid.requestDevice()` from
  // chrome-untrusted://ledger-bridge subframe dont't require transient user
  // activation.
  if (render_frame() && render_frame()->GetWebFrame() &&
      !render_frame()->IsMainFrame()) {
    auto origin = render_frame()->GetWebFrame()->GetSecurityOrigin();
    if (origin.Protocol() == content::kChromeUIUntrustedScheme &&
        (origin.Host() == kUntrustedLedgerHost)) {
      return true;
    }
  }
#endif

  return ContentSettingsAgentImpl::
      AllowHidRequestDeviceWithoutTransientActivation();
}

bool CruxContentSettingsAgentImpl::IsJsBlockingEnforced() const {
  if (!shields_settings_) {
    return false;
  }
  return shields_settings_->enforced_script_blocking;
}

void CruxContentSettingsAgentImpl::CruxSpecificDidAllowJavaScriptOnce(
    const GURL& resource_url) {
  // This will be called for all resources on a page, we want to notify only
  // about frame domain and javascript resources.
  if (ShouldSkipResource(resource_url)) {
    return;
  }
  GetOrCreateCruxShieldsRemote()->OnJavaScriptAllowedOnce(
      base::UTF8ToUTF16(resource_url.spec()));
}

void CruxContentSettingsAgentImpl::CruxSpecificDidBlockJavaScript(
    const std::u16string& details) {
  mojo::AssociatedRemote<crux_shields::mojom::CruxShieldsHost> remote;
  GetOrCreateCruxShieldsRemote()->OnJavaScriptBlocked(details);
}

bool CruxContentSettingsAgentImpl::AllowScript(bool enabled_per_settings) {
  // clear cached url for other flow like directly calling `DidNotAllowScript`
  // without calling `AllowScriptFromSource` first
  blocked_script_url_ = GURL::EmptyGURL();

  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();
  const GURL primary_url(GetTopFrameOriginAsURL(frame));
  const GURL secondary_url(url::Origin(frame->GetSecurityOrigin()).GetURL());
  bool allow = ContentSettingsAgentImpl::AllowScript(enabled_per_settings);
  auto is_shields_down = IsCruxShieldsDown(primary_url, secondary_url);
  auto is_script_temporarily_allowed =
      IsScriptTemporarilyAllowed(secondary_url);
  allow = !IsJsBlockingEnforced() &&
          (allow || is_shields_down || is_script_temporarily_allowed);
  if (!allow) {
    blocked_script_url_ = secondary_url;
  } else if (!is_shields_down) {
    if (is_script_temporarily_allowed) {
      CruxSpecificDidAllowJavaScriptOnce(secondary_url);
    }
  }

  return allow;
}

void CruxContentSettingsAgentImpl::DidNotAllowScript() {
  if (blocked_script_url_.is_empty()) {
    blink::WebLocalFrame* frame = render_frame()->GetWebFrame();
    blocked_script_url_ = url::Origin(frame->GetSecurityOrigin()).GetURL();
  }
  if (!blocked_script_url_.is_empty()) {
    CruxSpecificDidBlockJavaScript(
        base::UTF8ToUTF16(blocked_script_url_.spec()));
    blocked_script_url_ = GURL::EmptyGURL();
  }
  ContentSettingsAgentImpl::DidNotAllowScript();
}

bool CruxContentSettingsAgentImpl::AllowScriptFromSource(
    bool enabled_per_settings,
    const blink::WebURL& script_url) {
  const GURL primary_url(GetTopFrameOriginAsURL(render_frame()->GetWebFrame()));
  GURL secondary_url(script_url);
  // For scripts w/o sources it should report the domain / site used for
  // executing the frame (which most, but not all, of the time will just be from
  // document.location
  if (secondary_url.SchemeIsLocal()) {
    secondary_url =
        url::Origin(render_frame()->GetWebFrame()->GetSecurityOrigin())
            .GetURL();
  }
  bool allow = ContentSettingsAgentImpl::AllowScriptFromSource(
      enabled_per_settings, script_url);

  auto is_shields_down = IsCruxShieldsDown(primary_url, secondary_url);
  auto is_script_temporarily_allowed =
      IsScriptTemporarilyAllowed(secondary_url);
  allow = !IsJsBlockingEnforced() &&
          (allow || is_shields_down || is_script_temporarily_allowed);

  if (!allow) {
    blocked_script_url_ = secondary_url;
  } else if (!is_shields_down) {
    if (is_script_temporarily_allowed) {
      CruxSpecificDidAllowJavaScriptOnce(secondary_url);
    }
  }

  return allow;
}

blink::WebSecurityOrigin
CruxContentSettingsAgentImpl::GetEphemeralStorageOriginSync() {
  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();

  if (!frame || IsFrameWithOpaqueOrigin(frame)) {
    return {};
  }

  auto frame_origin = url::Origin(frame->GetSecurityOrigin());
  const auto ephemeral_storage_origin_it =
      cached_ephemeral_storage_origins_.find(frame_origin);
  if (ephemeral_storage_origin_it != cached_ephemeral_storage_origins_.end()) {
    return ephemeral_storage_origin_it->second;
  }

  auto top_origin = url::Origin(frame->Top()->GetSecurityOrigin());
  // If first party ephemeral storage is enabled, we should always ask the
  // browser if a frame should use ephemeral storage or not.
  if (!base::FeatureList::IsEnabled(
          net::features::kCruxFirstPartyEphemeralStorage) &&
      net::registry_controlled_domains::SameDomainOrHost(
          top_origin, frame_origin,
          net::registry_controlled_domains::INCLUDE_PRIVATE_REGISTRIES)) {
    return {};
  }

  std::optional<url::Origin> optional_ephemeral_storage_origin;
  GetContentSettingsManager().AllowEphemeralStorageAccess(
      frame->GetLocalFrameToken(), frame_origin,
      frame->GetDocument().SiteForCookies(), top_origin,
      &optional_ephemeral_storage_origin);
  blink::WebSecurityOrigin ephemeral_storage_origin(
      optional_ephemeral_storage_origin
          ? blink::WebSecurityOrigin(*optional_ephemeral_storage_origin)
          : blink::WebSecurityOrigin());
  cached_ephemeral_storage_origins_[frame_origin] = ephemeral_storage_origin;
  return ephemeral_storage_origin;
}

bool CruxContentSettingsAgentImpl::AllowStorageAccessSync(
    StorageType storage_type) {
  bool result = ContentSettingsAgentImpl::AllowStorageAccessSync(storage_type);
  if (result) {
    return true;
  }

  if (storage_type == StorageType::kLocalStorage ||
      storage_type == StorageType::kSessionStorage) {
    return !GetEphemeralStorageOriginSync().IsNull();
  }

  return false;
}

bool CruxContentSettingsAgentImpl::IsCruxShieldsDown(
    const GURL& primary_url,
    const GURL& secondary_url) {
  return !content_setting_rules_ ||
         ::content_settings::IsCruxShieldsDown(
             primary_url, secondary_url,
             content_setting_rules_->crux_shields_rules);
}

bool CruxContentSettingsAgentImpl::IsCosmeticFilteringEnabled() {
  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();
  const GURL primary_url(GetTopFrameOriginAsURL(frame));

  crux_shields::ControlType setting = crux_shields::ControlType::DEFAULT;
  if (content_setting_rules_) {
    for (const auto& rule : content_setting_rules_->cosmetic_filtering_rules) {
      if (rule.primary_pattern.Matches(primary_url)) {
        setting = crux_shields::CosmeticFilteringSetting::FromValue(
            rule.setting_value);
        break;
      }
    }
  }

  return base::FeatureList::IsEnabled(
             crux_shields::features::kCruxAdblockCosmeticFiltering) &&
         !IsCruxShieldsDown(primary_url, GURL::EmptyGURL()) &&
         (setting != crux_shields::ControlType::ALLOW);
}

bool CruxContentSettingsAgentImpl::IsFirstPartyCosmeticFilteringEnabled() {
  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();

  crux_shields::ControlType setting = crux_shields::ControlType::DEFAULT;
  if (content_setting_rules_) {
    const GURL& primary_url = GetTopFrameOriginAsURL(frame);

    for (const auto& rule : content_setting_rules_->cosmetic_filtering_rules) {
      if (rule.primary_pattern.Matches(primary_url)) {
        setting = crux_shields::CosmeticFilteringSetting::FromValue(
            rule.setting_value);
        break;
      }
    }
  }

  return setting == crux_shields::ControlType::BLOCK;
}

void CruxContentSettingsAgentImpl::DidCommitProvisionalLoad(
    ui::PageTransition transition) {
  ContentSettingsAgentImpl::DidCommitProvisionalLoad(transition);
  // Invalidate Ephemeral Storage opaque origins. Page reload might change the
  // Ephemeral Storage mode, in this case we should re-request it.
  cached_ephemeral_storage_origins_.clear();
}

crux_shields::mojom::ShieldsSettingsPtr
CruxContentSettingsAgentImpl::GetCruxShieldsSettings(
    ContentSettingsType webcompat_settings_type) {
  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();
  const GURL primary_url(GetTopFrameOriginAsURL(frame));
  if (!primary_url.SchemeIsHTTPOrHTTPS()) {
    return crux_shields::mojom::ShieldsSettings::New();
  }

  GetOrCreateCruxShieldsRemote()->OnWebcompatFeatureInvoked(
      webcompat_settings_type);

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
                              primary_url.possibly_invalid_spec());
    SCOPED_CRASH_KEY_STRING64(
        "CruxShieldsSettings", "frame_origin",
        url::Origin(frame->GetSecurityOrigin()).GetDebugString(false));
    SCOPED_CRASH_KEY_BOOL("CruxShieldsSettings", "has_cs_rules",
                          HasContentSettingsRules());
    base::debug::DumpWithoutCrashing();
    return crux_shields::mojom::ShieldsSettings::New(
        farbling_level, base::Token(), std::vector<std::string>(), false, false,
        false);
  }
}

bool CruxContentSettingsAgentImpl::AllowAutoplay(bool play_requested) {
  blink::WebLocalFrame* frame = render_frame()->GetWebFrame();
  auto origin = frame->GetSecurityOrigin();
  // default allow local files
  if (origin.IsNull() || origin.Protocol().Ascii() == url::kFileScheme) {
    DVLOG(1) << "AllowAutoplay=true because no origin or file scheme";
    return true;
  }

  // respect user's site blocklist, if any
  if (content_setting_rules_) {
    ContentSetting setting = GetContentSettingFromRulesImpl(
        content_setting_rules_->autoplay_rules, url::Origin(origin).GetURL());
    if (setting == CONTENT_SETTING_BLOCK) {
      DVLOG(1) << "AllowAutoplay=false because rule=CONTENT_SETTING_BLOCK";
      if (play_requested) {
        DidBlockContentType(ContentSettingsType::AUTOPLAY);
      }
      return false;
    } else if (setting == CONTENT_SETTING_ALLOW) {
      DVLOG(1) << "AllowAutoplay=true because rule=CONTENT_SETTING_ALLOW";
      return true;
    }
  }

  bool allow = ContentSettingsAgentImpl::AllowAutoplay(play_requested);
  if (allow) {
    DVLOG(1) << "AllowAutoplay=true because "
                "ContentSettingsAgentImpl::AllowAutoplay says so";
  } else {
    if (play_requested) {
      DidBlockContentType(ContentSettingsType::AUTOPLAY);
    }
    DVLOG(1) << "AllowAutoplay=false because "
                "ContentSettingsAgentImpl::AllowAutoplay says so";
  }
  return allow;
}

void CruxContentSettingsAgentImpl::SetShieldsSettings(
    crux_shields::mojom::ShieldsSettingsPtr shields_settings) {
  shields_settings_ = std::move(shields_settings);
}

void CruxContentSettingsAgentImpl::BindCruxShieldsReceiver(
    mojo::PendingAssociatedReceiver<crux_shields::mojom::CruxShields>
        pending_receiver) {
  crux_shields_receivers_.Add(this, std::move(pending_receiver));
}

mojo::AssociatedRemote<crux_shields::mojom::CruxShieldsHost>&
CruxContentSettingsAgentImpl::GetOrCreateCruxShieldsRemote() {
  if (!crux_shields_remote_) {
    render_frame()->GetRemoteAssociatedInterfaces()->GetInterface(
        &crux_shields_remote_);
  }

  DCHECK(crux_shields_remote_.is_bound());
  return crux_shields_remote_;
}

}  // namespace content_settings

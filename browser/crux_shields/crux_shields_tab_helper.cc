/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/crux_shields/crux_shields_tab_helper.h"

#include <string>
#include <utility>

#include "base/check_deref.h"
#include "base/i18n/number_formatting.h"
#include "base/metrics/histogram_macros.h"
#include "base/notreached.h"
#include "base/strings/utf_string_conversions.h"
#include "crux/browser/crux_shields/crux_shields_settings_service_factory.h"
#include "crux/browser/crux_shields/crux_shields_web_contents_observer.h"
#include "crux/components/crux_shields/core/browser/crux_shields_locale_utils.h"
#include "crux/components/crux_shields/core/browser/crux_shields_settings_service.h"
#include "crux/components/crux_shields/core/browser/crux_shields_utils.h"
#include "crux/components/crux_shields/core/common/crux_shield_constants.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/content_settings/cookie_settings_factory.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "components/content_settings/core/browser/cookie_settings.h"
#include "components/content_settings/core/common/content_settings_pattern.h"
#include "components/favicon/content/content_favicon_driver.h"
#include "components/prefs/pref_service.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/navigation_controller.h"
#include "content/public/browser/navigation_handle.h"
#include "content/public/browser/reload_type.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/web_contents.h"
#include "net/base/features.h"
#include "net/base/url_util.h"

using net::AppendQueryParameter;

namespace {

constexpr char kShieldsAllowScriptOnceHistogramName[] =
    "Crux.Shields.AllowScriptOnce";

}  // namespace

bool IsAdBlockOnlyModeSupportedAndFeatureEnabled() {
  return base::FeatureList::IsEnabled(
             crux_shields::features::kAdblockOnlyMode) &&
         crux_shields::IsAdblockOnlyModeSupportedForLocale(
             g_browser_process->GetApplicationLocale());
}

namespace crux_shields {

DEFINE_USER_DATA(CruxShieldsTabHelper);

// static
CruxShieldsTabHelper* CruxShieldsTabHelper::From(tabs::TabInterface* tab) {
  return tab ? Get(tab->GetUnownedUserDataHost()) : nullptr;
}

CruxShieldsTabHelper::CruxShieldsTabHelper(tabs::TabInterface& tab)
    : tabs::ContentsObservingTabFeature(tab),
      host_content_settings_map_(
          CHECK_DEREF(HostContentSettingsMapFactory::GetForProfile(
              tab.GetContents()->GetBrowserContext()))),
      crux_shields_settings_(
          CHECK_DEREF(CruxShieldsSettingsServiceFactory::GetForProfile(
              Profile::FromBrowserContext(
                  tab.GetContents()->GetBrowserContext())))),
      scoped_unowned_user_data_(tab.GetUnownedUserDataHost(), *this) {
  favicon::ContentFaviconDriver::FromWebContents(tab.GetContents())
      ->AddObserver(this);
  observation_.Observe(&*host_content_settings_map_);
  local_state_change_registrar_.Init(g_browser_process->local_state());
  local_state_change_registrar_.Add(
      crux_shields::prefs::kAdBlockOnlyModeEnabled,
      base::BindRepeating(
          &CruxShieldsTabHelper::OnShieldsAdBlockOnlyModeEnabledChanged,
          base::Unretained(this)));
}

CruxShieldsTabHelper::~CruxShieldsTabHelper() {
  if (auto* favicon_driver =
          favicon::ContentFaviconDriver::FromWebContents(web_contents())) {
    favicon_driver->RemoveObserver(this);
  }
}

void CruxShieldsTabHelper::DidFinishNavigation(
    content::NavigationHandle* navigation_handle) {
  if (navigation_handle->IsInMainFrame() && navigation_handle->HasCommitted() &&
      !navigation_handle->IsSameDocument()) {
    if (navigation_handle->GetReloadType() != content::ReloadType::NORMAL) {
      // We are navigating to a new page or force-reloading. Therefore, clear
      // the webcompat features listed.
      webcompat_features_invoked_.clear();
    }
    ClearAllResourcesList();

    if (!navigation_triggered_by_shields_changes_) {
      MaybeNotifyRepeatedReloads(navigation_handle);
    }

    navigation_triggered_by_shields_changes_ = false;
  }
}

void CruxShieldsTabHelper::MaybeNotifyRepeatedReloads(
    content::NavigationHandle* navigation_handle) {
  if (!IsAdBlockOnlyModeSupportedAndFeatureEnabled() ||
      g_browser_process->local_state()->GetBoolean(
          crux_shields::prefs::kAdBlockOnlyModeEnabled)) {
    // Do not notify if ad block only mode feature is disabled or shields ad
    // block only mode is already enabled.
    return;
  }

  const PrefService* prefs =
      Profile::FromBrowserContext(web_contents()->GetBrowserContext())
          ->GetPrefs();
  if (prefs->GetBoolean(
          crux_shields::prefs::kAdBlockOnlyModePromptDismissed)) {
    // Do not notify if the prompt has been dismissed.
    return;
  }

  if (navigation_handle->GetRestoreType() == content::RestoreType::kRestored) {
    // Do not notify if the navigation is a restore.
    return;
  }

  if (!PageTransitionCoreTypeIs(navigation_handle->GetPageTransition(),
                                ui::PAGE_TRANSITION_RELOAD)) {
    // Do not notify if the navigation is not a reload.
    return;
  }

  const base::Time current_time = base::Time::Now();
  if (!repeated_reloads_counter_ ||
      current_time - repeated_reloads_counter_->initial_reload_at >
          features::kAdblockOnlyModePromptAfterPageReloadsInterval.Get()) {
    repeated_reloads_counter_ = RepeatedReloadsCounter{
        .initial_reload_at = current_time,
        .reloads_count = 0,
    };
  }

  // If the page is reloaded between `kAdblockOnlyModePromptAfterPageReloadsMin`
  // and `kAdblockOnlyModePromptAfterPageReloadsMax` times in
  // `kAdblockOnlyModePromptAfterPageReloadsInterval`, notify observers.
  repeated_reloads_counter_->reloads_count++;
  if (repeated_reloads_counter_->reloads_count >=
          features::kAdblockOnlyModePromptAfterPageReloadsMin.Get() &&
      repeated_reloads_counter_->reloads_count <=
          features::kAdblockOnlyModePromptAfterPageReloadsMax.Get()) {
    for (Observer& observer : observer_list_) {
      observer.OnRepeatedReloadsDetected();
    }
  }
}

void CruxShieldsTabHelper::OnShieldsAdBlockOnlyModeEnabledChanged() {
  for (Observer& observer : observer_list_) {
    observer.OnShieldsAdBlockOnlyModeEnabledChanged();
  }
}

void CruxShieldsTabHelper::OnDiscardContents(
    tabs::TabInterface* tab,
    content::WebContents* old_contents,
    content::WebContents* new_contents) {
  if (auto* favicon_driver =
          favicon::ContentFaviconDriver::FromWebContents(old_contents)) {
    favicon_driver->RemoveObserver(this);
  }
  if (auto* favicon_driver =
          favicon::ContentFaviconDriver::FromWebContents(new_contents)) {
    favicon_driver->AddObserver(this);
  }

  // The blocked resources and invoked features belong to the old contents'
  // page.
  navigation_triggered_by_shields_changes_ = false;
  repeated_reloads_counter_.reset();
  webcompat_features_invoked_.clear();
  tabs::ContentsObservingTabFeature::OnDiscardContents(tab, old_contents,
                                                       new_contents);
  ClearAllResourcesList();
}

void CruxShieldsTabHelper::OnContentSettingChanged(
    const ContentSettingsPattern& primary_pattern,
    const ContentSettingsPattern& secondary_pattern,
    ContentSettingsTypeSet content_type_set) {
  if ((content_type_set.ContainsAllTypes() ||
       content_type_set.GetType() == ContentSettingsType::CRUX_SHIELDS) &&
      primary_pattern.Matches(GetCurrentSiteURL())) {
    for (Observer& obs : observer_list_) {
      obs.OnShieldsEnabledChanged();
    }
  }
}

void CruxShieldsTabHelper::OnFaviconUpdated(
    favicon::FaviconDriver* favicon_driver,
    NotificationIconType notification_icon_type,
    const GURL& icon_url,
    bool icon_url_changed,
    const gfx::Image& image) {
  for (Observer& obs : observer_list_) {
    obs.OnFaviconUpdated();
  }
}

void CruxShieldsTabHelper::ReloadWebContents() {
  navigation_triggered_by_shields_changes_ = true;

  web_contents()->GetController().Reload(content::ReloadType::NORMAL, true);
}

void CruxShieldsTabHelper::ClearAllResourcesList() {
  resource_list_blocked_ads_.clear();
  resource_list_http_redirects_.clear();
  resource_list_blocked_js_.clear();
  resource_list_blocked_fingerprints_.clear();
  resource_list_allowed_once_js_.clear();

  for (Observer& obs : observer_list_) {
    obs.OnResourcesChanged();
  }
}

void CruxShieldsTabHelper::AddObserver(Observer* obs) {
  observer_list_.AddObserver(obs);
}

void CruxShieldsTabHelper::RemoveObserver(Observer* obs) {
  observer_list_.RemoveObserver(obs);
}

base::WeakPtr<CruxShieldsTabHelper> CruxShieldsTabHelper::GetWeakPtr() {
  return weak_factory_.GetWeakPtr();
}

bool CruxShieldsTabHelper::HasObserver(Observer* observer) {
  return observer_list_.HasObserver(observer);
}

int CruxShieldsTabHelper::GetTotalBlockedCount() {
  return (resource_list_blocked_ads_.size() +
          resource_list_http_redirects_.size() +
          resource_list_blocked_js_.size() +
          resource_list_blocked_fingerprints_.size());
}

std::vector<GURL> CruxShieldsTabHelper::GetBlockedAdsList() {
  std::vector<GURL> blocked_ads(resource_list_blocked_ads_.begin(),
                                resource_list_blocked_ads_.end());

  return blocked_ads;
}

std::vector<GURL> CruxShieldsTabHelper::GetHttpRedirectsList() {
  std::vector<GURL> http_redirects(resource_list_http_redirects_.begin(),
                                   resource_list_http_redirects_.end());

  return http_redirects;
}

std::vector<GURL> CruxShieldsTabHelper::GetBlockedJsList() {
  std::vector<GURL> js_list(resource_list_blocked_js_.begin(),
                            resource_list_blocked_js_.end());
  return js_list;
}

std::vector<GURL> CruxShieldsTabHelper::GetAllowedJsList() {
  std::vector<GURL> js_list(resource_list_allowed_once_js_.begin(),
                            resource_list_allowed_once_js_.end());
  return js_list;
}

std::vector<GURL> CruxShieldsTabHelper::GetFingerprintsList() {
  std::vector<GURL> fingerprints_list(
      resource_list_blocked_fingerprints_.begin(),
      resource_list_blocked_fingerprints_.end());

  return fingerprints_list;
}

const base::flat_set<ContentSettingsType>&
CruxShieldsTabHelper::GetInvokedWebcompatFeatures() {
  return webcompat_features_invoked_;
}

bool CruxShieldsTabHelper::IsCruxShieldsEnabled() {
  return crux_shields_settings_->IsCruxShieldsEnabled(GetCurrentSiteURL());
}

bool CruxShieldsTabHelper::GetAllowElementBlockerInPrivateModeEnabled() {
  return crux_shields::GetAllowElementBlockerInPrivateModeEnabled(
      g_browser_process->local_state());
}

void CruxShieldsTabHelper::SetCruxShieldsEnabled(bool is_enabled) {
  crux_shields_settings_->SetCruxShieldsEnabled(is_enabled,
                                                  GetCurrentSiteURL());

  if (IsAdBlockOnlyModeSupportedAndFeatureEnabled() && !is_enabled) {
    PrefService* prefs =
        Profile::FromBrowserContext(web_contents()->GetBrowserContext())
            ->GetPrefs();
    prefs->SetInteger(
        crux_shields::prefs::kShieldsDisabledCount,
        prefs->GetInteger(crux_shields::prefs::kShieldsDisabledCount) + 1);
  }

  ReloadWebContents();
}

bool CruxShieldsTabHelper::IsCruxShieldsAdBlockOnlyModeEnabled() {
  return IsAdBlockOnlyModeSupportedAndFeatureEnabled() &&
         g_browser_process->local_state()->GetBoolean(
             crux_shields::prefs::kAdBlockOnlyModeEnabled);
}

void CruxShieldsTabHelper::SetCruxShieldsAdBlockOnlyModeEnabled(
    bool is_enabled) {
  g_browser_process->local_state()->SetBoolean(
      crux_shields::prefs::kAdBlockOnlyModeEnabled, is_enabled);
  ReloadWebContents();
}

bool CruxShieldsTabHelper::ShouldShowShieldsDisabledAdBlockOnlyModePrompt() {
  PrefService* prefs =
      Profile::FromBrowserContext(web_contents()->GetBrowserContext())
          ->GetPrefs();
  return IsAdBlockOnlyModeSupportedAndFeatureEnabled() &&
         !prefs->GetBoolean(
             crux_shields::prefs::kAdBlockOnlyModePromptDismissed) &&
         prefs->GetInteger(crux_shields::prefs::kShieldsDisabledCount) >=
             features::kAdblockOnlyModePromptAfterShieldsDisabledCount.Get();
}

void CruxShieldsTabHelper::SetCruxShieldsAdBlockOnlyModePromptDismissed() {
  PrefService* prefs =
      Profile::FromBrowserContext(web_contents()->GetBrowserContext())
          ->GetPrefs();
  prefs->SetBoolean(crux_shields::prefs::kAdBlockOnlyModePromptDismissed,
                    true);
}

GURL CruxShieldsTabHelper::GetCurrentSiteURL() const {
  return web_contents()->GetLastCommittedURL();
}

GURL CruxShieldsTabHelper::GetFaviconURL(bool refresh) {
  auto url = GURL("chrome://favicon2/");
  url = AppendQueryParameter(url, "size", "16");
  url = AppendQueryParameter(url, "scaleFactor", "2x");
  url = AppendQueryParameter(url, "showFallbackMonogram", "");
  url = AppendQueryParameter(url, "pageUrl",
                             GetCurrentSiteURL().GetWithoutFilename().spec());

  if (refresh) {
    url = AppendQueryParameter(
        url, "v",
        base::UTF16ToUTF8(base::FormatNumber(
            base::Time::Now().InMillisecondsFSinceUnixEpoch())));
  }

  return url;
}

mojom::AdBlockMode CruxShieldsTabHelper::GetAdBlockMode() {
  return crux_shields_settings_->GetAdBlockMode(GetCurrentSiteURL());
}

mojom::FingerprintMode CruxShieldsTabHelper::GetFingerprintMode() {
  return crux_shields_settings_->GetFingerprintMode(GetCurrentSiteURL());
}

mojom::CookieBlockMode CruxShieldsTabHelper::GetCookieBlockMode() {
  auto cookie_settings = CookieSettingsFactory::GetForProfile(
      Profile::FromBrowserContext(web_contents()->GetBrowserContext()));

  const ControlType control_type = crux_shields::GetCookieControlType(
      &*host_content_settings_map_, cookie_settings.get(), GetCurrentSiteURL());

  switch (control_type) {
    case ControlType::ALLOW:
      return mojom::CookieBlockMode::ALLOW;
    case ControlType::BLOCK_THIRD_PARTY:
      return mojom::CookieBlockMode::CROSS_SITE_BLOCKED;
    case ControlType::BLOCK:
      return mojom::CookieBlockMode::BLOCKED;
    case ControlType::DEFAULT:
      break;
  }
  NOTREACHED() << "Unexpected value for control_type: "
               << std::to_underlying(control_type);
}

mojom::HttpsUpgradeMode CruxShieldsTabHelper::GetHttpsUpgradeMode() {
  ControlType control_type = crux_shields::GetHttpsUpgradeControlType(
      &*host_content_settings_map_, GetCurrentSiteURL());
  if (control_type == ControlType::ALLOW) {
    return mojom::HttpsUpgradeMode::DISABLED_MODE;
  } else if (control_type == ControlType::BLOCK) {
    return mojom::HttpsUpgradeMode::STRICT_MODE;
  } else if (control_type == ControlType::BLOCK_THIRD_PARTY) {
    return mojom::HttpsUpgradeMode::STANDARD_MODE;
  } else {
    return mojom::HttpsUpgradeMode::STANDARD_MODE;
  }
}

bool CruxShieldsTabHelper::GetNoScriptEnabled() {
  return crux_shields_settings_->IsNoScriptEnabled(GetCurrentSiteURL());
}

void CruxShieldsTabHelper::SetAdBlockMode(mojom::AdBlockMode mode) {
  crux_shields_settings_->SetAdBlockMode(mode, GetCurrentSiteURL());

  ReloadWebContents();
}

void CruxShieldsTabHelper::SetCookieBlockMode(mojom::CookieBlockMode mode) {
  auto* prefs = Profile::FromBrowserContext(web_contents()->GetBrowserContext())
                    ->GetPrefs();
  ControlType control_type = ControlType::BLOCK;

  switch (mode) {
    case mojom::CookieBlockMode::ALLOW:
      control_type = ControlType::ALLOW;
      break;
    case mojom::CookieBlockMode::CROSS_SITE_BLOCKED:
      control_type = ControlType::BLOCK_THIRD_PARTY;
      break;
    case mojom::CookieBlockMode::BLOCKED:
      control_type = ControlType::BLOCK;
      break;
  }

  crux_shields::SetCookieControlType(&*host_content_settings_map_, prefs,
                                      control_type, GetCurrentSiteURL(),
                                      g_browser_process->local_state());

  ReloadWebContents();
}

void CruxShieldsTabHelper::SetHttpsUpgradeMode(mojom::HttpsUpgradeMode mode) {
  ControlType control_type;
  if (mode == mojom::HttpsUpgradeMode::DISABLED_MODE) {
    control_type = ControlType::ALLOW;
  } else if (mode == mojom::HttpsUpgradeMode::STRICT_MODE) {
    control_type = ControlType::BLOCK;
  } else if (mode == mojom::HttpsUpgradeMode::STANDARD_MODE) {
    control_type = ControlType::BLOCK_THIRD_PARTY;
  } else {
    control_type = ControlType::DEFAULT;
  }
  crux_shields::SetHttpsUpgradeControlType(&*host_content_settings_map_,
                                            control_type, GetCurrentSiteURL(),
                                            g_browser_process->local_state());

  ReloadWebContents();
}

void CruxShieldsTabHelper::SetIsNoScriptEnabled(bool is_enabled) {
  crux_shields_settings_->SetNoScriptEnabled(is_enabled, GetCurrentSiteURL());

  ReloadWebContents();
}

void CruxShieldsTabHelper::BlockAllowedScripts(
    const std::vector<std::string>& origins) {
  CruxShieldsWebContentsObserver* observer =
      CruxShieldsWebContentsObserver::FromWebContents(web_contents());
  if (!observer) {
    return;
  }
  observer->BlockAllowedScripts(origins);
  ReloadWebContents();
}

void CruxShieldsTabHelper::AllowScriptsOnce(
    const std::vector<std::string>& origins) {
  CruxShieldsWebContentsObserver* observer =
      CruxShieldsWebContentsObserver::FromWebContents(web_contents());
  if (!observer) {
    return;
  }
  UMA_HISTOGRAM_BOOLEAN(kShieldsAllowScriptOnceHistogramName, true);
  observer->AllowScriptsOnce(origins);
  ReloadWebContents();
}

void CruxShieldsTabHelper::HandleItemBlocked(const std::string& block_type,
                                              const std::string& subresource) {
  auto subres = GURL(subresource);

  if (block_type == kAds) {
    resource_list_blocked_ads_.insert(subres);
  } else if (block_type == kHTTPUpgradableResources) {
    resource_list_http_redirects_.insert(subres);
  } else if (block_type == kJavaScript) {
    resource_list_blocked_js_.insert(subres);
  } else if (block_type == kFingerprintingV2) {
    resource_list_blocked_fingerprints_.insert(subres);
  }

  for (Observer& obs : observer_list_) {
    obs.OnResourcesChanged();
  }
}

void CruxShieldsTabHelper::HandleItemAllowedOnce(
    const std::string& allowed_once_type,
    const std::string& subresource) {
  GURL subres(subresource);
  if (allowed_once_type != kJavaScript) {
    return;
  }
  if (resource_list_allowed_once_js_.contains(subres)) {
    return;
  }
  resource_list_allowed_once_js_.insert(std::move(subres));

  for (Observer& obs : observer_list_) {
    obs.OnResourcesChanged();
  }
}

void CruxShieldsTabHelper::HandleWebcompatFeatureInvoked(
    ContentSettingsType webcompat_content_settings) {
  if (webcompat_content_settings > ContentSettingsType::CRUX_WEBCOMPAT_NONE &&
      webcompat_content_settings < ContentSettingsType::CRUX_WEBCOMPAT_ALL) {
    webcompat_features_invoked_.insert(webcompat_content_settings);
  }

  for (Observer& obs : observer_list_) {
    obs.OnResourcesChanged();
  }
}

void CruxShieldsTabHelper::SetWebcompatEnabled(
    ContentSettingsType webcompat_settings_type,
    bool enabled) {
  crux_shields::SetWebcompatEnabled(
      &*host_content_settings_map_, webcompat_settings_type, enabled,
      GetCurrentSiteURL(), g_browser_process->local_state());
  ReloadWebContents();
}

base::flat_map<ContentSettingsType, bool>
CruxShieldsTabHelper::GetWebcompatSettings() {
  const GURL& current_site_url = GetCurrentSiteURL();
  base::flat_map<ContentSettingsType, bool> result;
  for (auto webcompat_settings_type = ContentSettingsType::CRUX_WEBCOMPAT_NONE;
       webcompat_settings_type != ContentSettingsType::CRUX_WEBCOMPAT_ALL;
       webcompat_settings_type = static_cast<ContentSettingsType>(
           static_cast<int32_t>(webcompat_settings_type) + 1)) {
    const bool enabled = crux_shields::IsWebcompatEnabled(
        &*host_content_settings_map_, webcompat_settings_type,
        current_site_url);
    result[webcompat_settings_type] = enabled;
  }
  return result;
}

}  // namespace crux_shields

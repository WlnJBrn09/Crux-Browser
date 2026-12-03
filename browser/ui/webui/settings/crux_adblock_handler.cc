/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/settings/crux_adblock_handler.h"

#include <string>
#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/feature_list.h"
#include "base/functional/bind.h"
#include "base/json/values_util.h"
#include "base/values.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/components/crux_adblock/resources/grit/crux_adblock_generated_map.h"
#include "crux/components/crux_shields/core/browser/ad_block_component_service_manager.h"
#include "crux/components/crux_shields/core/browser/ad_block_custom_filters_provider.h"
#include "crux/components/crux_shields/core/browser/ad_block_custom_resource_provider.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "crux/components/crux_shields/core/common/pref_names.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/global_browser_collection.h"
#include "chrome/browser/ui/singleton_tabs.h"
#include "content/public/browser/web_ui.h"
#include "net/base/ip_address.h"
#include "net/base/url_util.h"
#include "ui/base/l10n/time_format.h"
#include "url/gurl.h"

namespace {

// Whether a URL has an http(s) scheme and a non-empty host.
bool HasWebScheme(const GURL& url) {
  return url.is_valid() && url.SchemeIsHTTPOrHTTPS() && url.has_host();
}

// Whether a subscription URL may be fetched by the browser process. Custom
// filter-list URLs are user-intended, but the string arrives over WebUI IPC
// from a renderer, so the download must not become an SSRF primitive:
// http(s) only, and no loopback / link-local / private IP literals or
// local hostnames. (DNS names that resolve privately are handled by the
// network stack's usual protections; the literal checks cover the cases
// that can be decided without a lookup.)
bool IsFetchableSubscriptionUrl(const GURL& url) {
  if (!HasWebScheme(url)) {
    return false;
  }
  const std::string_view host = url.host();
  if (net::IsLocalHostname(host)) {
    return false;
  }
  if (url.HostIsIPAddress()) {
    const std::optional<net::IPAddress> ip =
        net::IPAddress::FromIPLiteral(host);
    if (!ip || !ip->IsPubliclyRoutable()) {
      return false;
    }
  }
  return true;
}

}  // namespace

CruxAdBlockHandler::CruxAdBlockHandler() = default;

CruxAdBlockHandler::~CruxAdBlockHandler() = default;

void CruxAdBlockHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "crux_adblock.getRegionalLists",
      base::BindRepeating(&CruxAdBlockHandler::GetRegionalLists,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.enableFilterList",
      base::BindRepeating(&CruxAdBlockHandler::EnableFilterList,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.updateFilterLists",
      base::BindRepeating(&CruxAdBlockHandler::UpdateFilterLists,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.getListSubscriptions",
      base::BindRepeating(&CruxAdBlockHandler::GetListSubscriptions,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.getCustomFilters",
      base::BindRepeating(&CruxAdBlockHandler::GetCustomFilters,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.addSubscription",
      base::BindRepeating(&CruxAdBlockHandler::AddSubscription,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.setSubscriptionEnabled",
      base::BindRepeating(&CruxAdBlockHandler::SetSubscriptionEnabled,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.updateSubscription",
      base::BindRepeating(&CruxAdBlockHandler::UpdateSubscription,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.deleteSubscription",
      base::BindRepeating(&CruxAdBlockHandler::DeleteSubscription,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.viewSubscription",
      base::BindRepeating(&CruxAdBlockHandler::ViewSubscriptionSource,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.updateCustomFilters",
      base::BindRepeating(&CruxAdBlockHandler::UpdateCustomFilters,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.getCustomScriptlets",
      base::BindRepeating(&CruxAdBlockHandler::GetCustomScriptlets,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.addCustomScriptlet",
      base::BindRepeating(&CruxAdBlockHandler::AddCustomScriptlet,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.updateCustomScriptlet",
      base::BindRepeating(&CruxAdBlockHandler::UpdateCustomScriptlet,
                          base::Unretained(this)));

  web_ui()->RegisterMessageCallback(
      "crux_adblock.removeCustomScriptlet",
      base::BindRepeating(&CruxAdBlockHandler::RemoveCustomScriptlet,
                          base::Unretained(this)));
  pref_change_registrar_.Init(g_browser_process->local_state());
}

void CruxAdBlockHandler::OnJavascriptAllowed() {
  service_observer_.Observe(g_crux_browser_process->ad_block_service()
                                ->subscription_service_manager());
  custom_resources_observer_.Observe(
      g_crux_browser_process->ad_block_service()->custom_resource_provider());
  pref_change_registrar_.Add(
      crux_shields::prefs::kAdBlockCustomFilters,
      base::BindRepeating(&CruxAdBlockHandler::RefreshCustomFilters,
                          weak_factory_.GetWeakPtr()));
}

void CruxAdBlockHandler::OnJavascriptDisallowed() {
  service_observer_.Reset();
  custom_resources_observer_.Reset();
  pref_change_registrar_.RemoveAll();
}

void CruxAdBlockHandler::OnServiceUpdateEvent() {
  if (!IsJavascriptAllowed()) {
    return;
  }

  RefreshSubscriptionsList();
}

void CruxAdBlockHandler::OnCustomResourcesChanged() {
  if (!IsJavascriptAllowed()) {
    return;
  }
  FireWebUIListener("crux_adblock.onCustomResourcesChanged");
}

void CruxAdBlockHandler::GetRegionalLists(const base::ListValue& args) {
  AllowJavascript();
  auto regional_lists = g_crux_browser_process->ad_block_service()
                            ->component_service_manager()
                            ->GetRegionalLists();

  ResolveJavascriptCallback(args[0], regional_lists);
}

void CruxAdBlockHandler::EnableFilterList(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 2U);

  if (!args[0].is_string() || !args[1].is_bool()) {
    return;
  }

  std::string uuid = args[0].GetString();
  bool enabled = args[1].GetBool();

  g_crux_browser_process->ad_block_service()
      ->component_service_manager()
      ->EnableFilterList(uuid, enabled);
}

void CruxAdBlockHandler::UpdateFilterLists(const base::ListValue& args) {
  AllowJavascript();

  DCHECK_EQ(args.size(), 1U);
  if (!args[0].is_string()) {
    return;
  }

  std::string callback_id = args[0].GetString();

  g_crux_browser_process->ad_block_service()
      ->component_service_manager()
      ->UpdateFilterLists(
          base::BindOnce(&CruxAdBlockHandler::OnFilterListsUpdated,
                         weak_factory_.GetWeakPtr(), std::move(callback_id)));
}

void CruxAdBlockHandler::GetListSubscriptions(const base::ListValue& args) {
  AllowJavascript();
  ResolveJavascriptCallback(args[0], GetSubscriptions());
}

void CruxAdBlockHandler::GetCustomFilters(const base::ListValue& args) {
  AllowJavascript();
  const std::string custom_filters = g_crux_browser_process->ad_block_service()
                                         ->custom_filters_provider()
                                         ->GetCustomFilters();

  ResolveJavascriptCallback(args[0], base::Value(custom_filters));
}

void CruxAdBlockHandler::AddSubscription(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);

  if (!IsFetchableSubscriptionUrl(subscription_url)) {
    return;
  }

  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->CreateSubscription(subscription_url);

  RefreshSubscriptionsList();
}

void CruxAdBlockHandler::SetSubscriptionEnabled(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 2U);
  AllowJavascript();
  if (!args[0].is_string() || !args[1].is_bool()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  bool enabled = args[1].GetBool();
  const GURL subscription_url = GURL(subscription_url_string);
  // Enabling a subscription triggers a download, so it needs the fetchable
  // check; disabling one must stay possible for any stored web URL.
  if (!HasWebScheme(subscription_url) ||
      (enabled && !IsFetchableSubscriptionUrl(subscription_url))) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->EnableSubscription(subscription_url, enabled);

  RefreshSubscriptionsList();
}

void CruxAdBlockHandler::UpdateSubscription(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);

  if (!IsFetchableSubscriptionUrl(subscription_url)) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->RefreshSubscription(subscription_url, true);
}

void CruxAdBlockHandler::DeleteSubscription(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!HasWebScheme(subscription_url)) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->DeleteSubscription(subscription_url);

  RefreshSubscriptionsList();
}

void CruxAdBlockHandler::ViewSubscriptionSource(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!HasWebScheme(subscription_url)) {
    return;
  }

  const GURL file_url = g_crux_browser_process->ad_block_service()
                            ->subscription_service_manager()
                            ->GetListTextFileUrl(subscription_url);

  auto* browser = GlobalBrowserCollection::GetInstance()->FindBrowserWithTab(
      web_ui()->GetWebContents());
  ShowSingletonTabOverwritingNTP(browser, file_url);
}

void CruxAdBlockHandler::UpdateCustomFilters(const base::ListValue& args) {
  if (!args[0].is_string()) {
    return;
  }

  std::string custom_filters = args[0].GetString();
  g_crux_browser_process->ad_block_service()
      ->custom_filters_provider()
      ->UpdateCustomFilters(custom_filters);
}

void CruxAdBlockHandler::GetCustomScriptlets(const base::ListValue& args) {
  CHECK(args.size() == 1u && args[0].is_string());

  g_crux_browser_process->ad_block_service()
      ->custom_resource_provider()
      ->GetCustomResources(
          base::BindOnce(&CruxAdBlockHandler::OnGetCustomScriptlets,
                         weak_factory_.GetWeakPtr(), args[0].GetString()));
}

void CruxAdBlockHandler::OnGetCustomScriptlets(const std::string& callback_id,
                                                base::Value custom_resources) {
  AllowJavascript();
  ResolveJavascriptCallback(callback_id, custom_resources);
}

void CruxAdBlockHandler::AddCustomScriptlet(const base::ListValue& args) {
  CHECK(args.size() == 2u && args[0].is_string() && args[1].is_dict());

  g_crux_browser_process->ad_block_service()
      ->custom_resource_provider()
      ->AddResource(
          Profile::FromWebUI(web_ui())->GetPrefs(), args[1],
          base::BindOnce(&CruxAdBlockHandler::OnScriptletUpdateStatus,
                         weak_factory_.GetWeakPtr(), args[0].GetString()));
}

void CruxAdBlockHandler::UpdateCustomScriptlet(const base::ListValue& args) {
  CHECK(args.size() == 3u && args[0].is_string() && args[1].is_string() &&
        args[2].is_dict());

  g_crux_browser_process->ad_block_service()
      ->custom_resource_provider()
      ->UpdateResource(
          Profile::FromWebUI(web_ui())->GetPrefs(), args[1].GetString(),
          args[2],
          base::BindOnce(&CruxAdBlockHandler::OnScriptletUpdateStatus,
                         weak_factory_.GetWeakPtr(), args[0].GetString()));
}

void CruxAdBlockHandler::RemoveCustomScriptlet(const base::ListValue& args) {
  CHECK(args.size() == 2u && args[0].is_string() && args[1].is_string());

  g_crux_browser_process->ad_block_service()
      ->custom_resource_provider()
      ->RemoveResource(
          Profile::FromWebUI(web_ui())->GetPrefs(), args[1].GetString(),
          base::BindOnce(&CruxAdBlockHandler::OnScriptletUpdateStatus,
                         weak_factory_.GetWeakPtr(), args[0].GetString()));
}

void CruxAdBlockHandler::OnScriptletUpdateStatus(
    const std::string& callback_id,
    crux_shields::AdBlockCustomResourceProvider::ErrorCode error_code) {
  AllowJavascript();
  ResolveJavascriptCallback(callback_id,
                            base::Value(static_cast<int>(error_code)));
}

void CruxAdBlockHandler::RefreshSubscriptionsList() {
  FireWebUIListener("crux_adblock.onGetListSubscriptions", GetSubscriptions());
}

void CruxAdBlockHandler::RefreshCustomFilters() {
  const std::string& custom_filters =
      g_crux_browser_process->ad_block_service()
          ->custom_filters_provider()
          ->GetCustomFilters();
  FireWebUIListener("crux_adblock.onCustomFiltersChanged",
                    base::Value(custom_filters));
}

base::ListValue CruxAdBlockHandler::GetSubscriptions() {
  auto list_subscriptions = g_crux_browser_process->ad_block_service()
                                ->subscription_service_manager()
                                ->GetSubscriptions();

  base::ListValue list_value;
  base::Time now = base::Time::Now();

  for (const auto& subscription : list_subscriptions) {
    base::DictValue dict;

    base::TimeDelta relative_time_delta =
        now - subscription.last_successful_update_attempt;

    auto time_str = ui::TimeFormat::Simple(
        ui::TimeFormat::Format::FORMAT_ELAPSED,
        ui::TimeFormat::Length::LENGTH_LONG, relative_time_delta);

    dict.Set("subscription_url", subscription.subscription_url.spec());
    dict.Set("enabled", subscription.enabled);
    dict.Set("last_update_attempt",
             subscription.last_update_attempt.InMillisecondsFSinceUnixEpoch());
    dict.Set("last_successful_update_attempt",
             subscription.last_successful_update_attempt
                 .InMillisecondsFSinceUnixEpoch());
    dict.Set("last_updated_pretty_text", time_str);
    if (subscription.homepage) {
      dict.Set("homepage", *subscription.homepage);
    }
    if (subscription.title && !subscription.title->empty()) {
      dict.Set("title", *subscription.title);
    } else {
      dict.Set("title", subscription.subscription_url.spec());
    }

    list_value.Append(std::move(dict));
  }

  return list_value;
}

void CruxAdBlockHandler::OnFilterListsUpdated(std::string callback_id,
                                               bool success) {
  if (!IsJavascriptAllowed()) {
    return;
  }

  if (success) {
    ResolveJavascriptCallback(base::Value(callback_id), base::Value());
  } else {
    RejectJavascriptCallback(base::Value(callback_id), base::Value());
  }
}

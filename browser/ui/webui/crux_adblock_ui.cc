/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/webui/crux_adblock_ui.h"

#include <memory>
#include <string>
#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/scoped_observation.h"
#include "base/values.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/ui/webui/crux_webui_source.h"
#include "crux/components/crux_adblock/resources/grit/crux_adblock_generated_map.h"
#include "crux/components/crux_shields/core/browser/ad_block_component_service_manager.h"
#include "crux/components/crux_shields/core/browser/ad_block_custom_filters_provider.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/components/crux_shields/core/browser/ad_block_subscription_service_manager.h"
#include "crux/components/crux_shields/core/browser/ad_block_subscription_service_manager_observer.h"
#include "crux/components/constants/webui_url_constants.h"
#include "build/build_config.h"
#include "chrome/browser/profiles/profile.h"
#include "components/grit/crux_components_resources.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "ui/base/mojom/window_open_disposition.mojom.h"

#if BUILDFLAG(IS_ANDROID)
#include "chrome/browser/android/tab_web_contents_delegate_android.h"  // nogncheck crbug.com/40147906
#include "content/public/browser/web_contents.h"
#else
#include "chrome/browser/ui/browser_window/public/global_browser_collection.h"
#include "chrome/browser/ui/navigator/browser_navigator_params.h"
#include "chrome/browser/ui/singleton_tabs.h"
#endif

namespace {

class AdblockDOMHandler
    : public content::WebUIMessageHandler,
      public crux_shields::AdBlockSubscriptionServiceManagerObserver {
 public:
  AdblockDOMHandler();
  AdblockDOMHandler(const AdblockDOMHandler&) = delete;
  AdblockDOMHandler& operator=(const AdblockDOMHandler&) = delete;
  ~AdblockDOMHandler() override;

  // WebUIMessageHandler implementation.
  void RegisterMessages() override;

  // crux_shields::AdblockSubscriptionServiceManagerObserver overrides:
  void OnServiceUpdateEvent() override;

  void OnJavascriptAllowed() override;
  void OnJavascriptDisallowed() override;

 private:
  void HandleEnableFilterList(const base::ListValue& args);
  void HandleGetCustomFilters(const base::ListValue& args);
  void HandleGetRegionalLists(const base::ListValue& args);
  void HandleGetListSubscriptions(const base::ListValue& args);
  void HandleUpdateCustomFilters(const base::ListValue& args);
  void HandleSubmitNewSubscription(const base::ListValue& args);
  void HandleSetSubscriptionEnabled(const base::ListValue& args);
  void HandleDeleteSubscription(const base::ListValue& args);
  void HandleRefreshSubscription(const base::ListValue& args);
  void HandleViewSubscriptionSource(const base::ListValue& args);

  void RefreshSubscriptionsList();

  base::ScopedObservation<
      crux_shields::AdBlockSubscriptionServiceManager,
      crux_shields::AdBlockSubscriptionServiceManagerObserver>
      service_observer_{this};
};

AdblockDOMHandler::AdblockDOMHandler() = default;

AdblockDOMHandler::~AdblockDOMHandler() = default;

void AdblockDOMHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "crux_adblock.enableFilterList",
      base::BindRepeating(&AdblockDOMHandler::HandleEnableFilterList,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.getCustomFilters",
      base::BindRepeating(&AdblockDOMHandler::HandleGetCustomFilters,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.getRegionalLists",
      base::BindRepeating(&AdblockDOMHandler::HandleGetRegionalLists,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.getListSubscriptions",
      base::BindRepeating(&AdblockDOMHandler::HandleGetListSubscriptions,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.updateCustomFilters",
      base::BindRepeating(&AdblockDOMHandler::HandleUpdateCustomFilters,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.submitNewSubscription",
      base::BindRepeating(&AdblockDOMHandler::HandleSubmitNewSubscription,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.setSubscriptionEnabled",
      base::BindRepeating(&AdblockDOMHandler::HandleSetSubscriptionEnabled,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.deleteSubscription",
      base::BindRepeating(&AdblockDOMHandler::HandleDeleteSubscription,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.refreshSubscription",
      base::BindRepeating(&AdblockDOMHandler::HandleRefreshSubscription,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "crux_adblock.viewSubscriptionSource",
      base::BindRepeating(&AdblockDOMHandler::HandleViewSubscriptionSource,
                          base::Unretained(this)));
}

void AdblockDOMHandler::OnJavascriptAllowed() {
  service_observer_.Observe(g_crux_browser_process->ad_block_service()
                                ->subscription_service_manager());
}

void AdblockDOMHandler::OnJavascriptDisallowed() {
  service_observer_.Reset();
}

void AdblockDOMHandler::OnServiceUpdateEvent() {
  if (!IsJavascriptAllowed()) {
    return;
  }
  RefreshSubscriptionsList();
}

void AdblockDOMHandler::HandleEnableFilterList(const base::ListValue& args) {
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

void AdblockDOMHandler::HandleGetCustomFilters(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 0U);
  AllowJavascript();
  const std::string custom_filters = g_crux_browser_process->ad_block_service()
                                         ->custom_filters_provider()
                                         ->GetCustomFilters();
  CallJavascriptFunction("crux_adblock.onGetCustomFilters",
                         base::Value(custom_filters));
}

void AdblockDOMHandler::HandleGetRegionalLists(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 0U);
  AllowJavascript();
  auto regional_lists = g_crux_browser_process->ad_block_service()
                            ->component_service_manager()
                            ->GetRegionalLists();
  CallJavascriptFunction("crux_adblock.onGetRegionalLists", regional_lists);
}

void AdblockDOMHandler::HandleGetListSubscriptions(
    const base::ListValue& args) {
  DCHECK_EQ(args.size(), 0U);
  AllowJavascript();
  RefreshSubscriptionsList();
}

void AdblockDOMHandler::HandleUpdateCustomFilters(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  if (!args[0].is_string()) {
    return;
  }

  std::string custom_filters = args[0].GetString();
  g_crux_browser_process->ad_block_service()
      ->custom_filters_provider()
      ->UpdateCustomFiltersFromSettings(
          Profile::FromWebUI(web_ui())->GetPrefs(), custom_filters);
}

void AdblockDOMHandler::HandleSubmitNewSubscription(
    const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!subscription_url.is_valid()) {
    return;
  }

  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->CreateSubscription(subscription_url);
  RefreshSubscriptionsList();
}

void AdblockDOMHandler::HandleSetSubscriptionEnabled(
    const base::ListValue& args) {
  DCHECK_EQ(args.size(), 2U);
  AllowJavascript();
  if (!args[0].is_string() || !args[1].is_bool()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  bool enabled = args[1].GetBool();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!subscription_url.is_valid()) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->EnableSubscription(subscription_url, enabled);
  RefreshSubscriptionsList();
}

void AdblockDOMHandler::HandleDeleteSubscription(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!subscription_url.is_valid()) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->DeleteSubscription(subscription_url);
  RefreshSubscriptionsList();
}

void AdblockDOMHandler::HandleRefreshSubscription(const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  // This handler does not call Javascript directly, but refreshing the
  // subscription will trigger the observer later, which will require it.
  AllowJavascript();
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!subscription_url.is_valid()) {
    return;
  }
  g_crux_browser_process->ad_block_service()
      ->subscription_service_manager()
      ->RefreshSubscription(subscription_url, true);
}

void AdblockDOMHandler::HandleViewSubscriptionSource(
    const base::ListValue& args) {
  DCHECK_EQ(args.size(), 1U);
  if (!args[0].is_string()) {
    return;
  }

  std::string subscription_url_string = args[0].GetString();
  const GURL subscription_url = GURL(subscription_url_string);
  if (!subscription_url.is_valid()) {
    return;
  }

  const GURL file_url = g_crux_browser_process->ad_block_service()
                            ->subscription_service_manager()
                            ->GetListTextFileUrl(subscription_url);

#if BUILDFLAG(IS_ANDROID)
  web_ui()->GetWebContents()->GetDelegate()->OpenURLFromTab(
      web_ui()->GetWebContents(),
      content::OpenURLParams(
          file_url, content::Referrer(),
          ui::mojom::WindowOpenDisposition::kNewForegroundTab,
          ui::PAGE_TRANSITION_AUTO_TOPLEVEL, false),
      /*navigation_handle_callback=*/{});
#else
  auto* browser = GlobalBrowserCollection::GetInstance()->FindBrowserWithTab(
      web_ui()->GetWebContents());
  ShowSingletonTabOverwritingNTP(browser, file_url);
#endif
}

// Convenience method to push updated subscription information to the UI.
void AdblockDOMHandler::RefreshSubscriptionsList() {
  DCHECK(IsJavascriptAllowed());
  auto list_subscriptions = g_crux_browser_process->ad_block_service()
                                ->subscription_service_manager()
                                ->GetSubscriptions();
  base::ListValue list_value;
  for (const auto& subscription : list_subscriptions) {
    base::DictValue dict;
    dict.Set("subscription_url", subscription.subscription_url.spec());
    dict.Set("enabled", subscription.enabled);
    dict.Set("last_update_attempt",
             subscription.last_update_attempt.InMillisecondsFSinceUnixEpoch());
    dict.Set("last_successful_update_attempt",
             subscription.last_successful_update_attempt
                 .InMillisecondsFSinceUnixEpoch());
    if (subscription.homepage) {
      dict.Set("homepage", *subscription.homepage);
    }
    if (subscription.title) {
      dict.Set("title", *subscription.title);
    }
    list_value.Append(std::move(dict));
  }
  CallJavascriptFunction("crux_adblock.onGetListSubscriptions", list_value);
}

}  // namespace

CruxAdblockUI::CruxAdblockUI(content::WebUI* web_ui)
    : WebUIController(web_ui) {
  CreateAndAddWebUIDataSource(web_ui, kAdblockHost, kCruxAdblockGenerated,
                              IDR_CRUX_ADBLOCK_HTML);
  web_ui->AddMessageHandler(std::make_unique<AdblockDOMHandler>());
}

CruxAdblockUI::~CruxAdblockUI() = default;

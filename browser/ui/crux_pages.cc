/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_pages.h"

#include <string_view>

#include "base/strings/strcat.h"
#include "crux/browser/ui/webui/webcompat_reporter/webcompat_reporter_dialog.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/constants/webui_url_constants.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/chrome_pages.h"
#include "chrome/browser/ui/navigator/browser_navigator_params.h"
#include "chrome/browser/ui/singleton_tabs.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/common/webui_url_constants.h"
#include "url/gurl.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_TALK)
#include "crux/components/sidebar/browser/constants.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/common/web_ui_constants.h"
#endif

namespace crux {

void ShowCruxRewards(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(kRewardsPageURL));
}

void ShowCruxAdblock(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(kCruxUIAdblockURL));
}

void ShowSync(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(
      browser, chrome::GetSettingsUrl(chrome::kSyncSetupSubPage));
}

void ShowCruxNewsConfigure(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(
      browser, GURL("crux://newtab/?openSettings=CruxNews"));
}

void ShowShortcutsPage(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(kShortcutsURL));
}

#if BUILDFLAG(ENABLE_CRUX_TALK)
void ShowCruxTalk(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(sidebar::kCruxTalkURL));
}
#endif

#if BUILDFLAG(ENABLE_AI_CHAT)
void ShowFullpageChat(BrowserWindowInterface* browser) {
  if (!ai_chat::features::IsAIChatHistoryEnabled()) {
    return;
  }
  ShowSingletonTabOverwritingNTP(browser, GURL(kAIChatUIURL));
}
#endif

void ShowWebcompatReporter(BrowserWindowInterface* browser) {
  content::WebContents* web_contents =
      browser->GetTabStripModel()->GetActiveWebContents();
  if (!web_contents) {
    return;
  }

  webcompat_reporter::OpenReporterDialog(
      web_contents, webcompat_reporter::UISource::kAppMenu);
}

#if BUILDFLAG(ENABLE_CRUX_WALLET)
void ShowCruxWallet(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(kCruxUIWalletURL));
}

void ShowCruxWalletTxNotificationUrl(BrowserWindowInterface* browser,
                                      GURL url) {
  if (url.GetWithEmptyPath() != GURL(kCruxUIWalletURL)) {
    return;
  }
  ShowSingletonTabOverwritingNTP(browser, url);
}

void ShowCruxWalletAccountCreation(BrowserWindowInterface* browser,
                                    std::string_view coin_name) {
  ShowSingletonTabOverwritingNTP(
      browser,
      GURL(base::StrCat({kCruxUIWalletAccountCreationURL, coin_name})));
}
#endif

void ShowAppsPage(BrowserWindowInterface* browser) {
  ShowSingletonTabOverwritingNTP(browser, GURL(chrome::kChromeUIAppsURL));
}

}  // namespace crux

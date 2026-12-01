/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_PAGES_H_
#define CRUX_BROWSER_UI_CRUX_PAGES_H_

#include <string_view>

#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_talk/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"

class Browser;
class BrowserWindowInterface;
class GURL;

namespace crux {

void ShowCruxAdblock(BrowserWindowInterface* browser);
void ShowWebcompatReporter(BrowserWindowInterface* browser);
void ShowCruxRewards(BrowserWindowInterface* browser);
#if BUILDFLAG(ENABLE_CRUX_WALLET)
void ShowCruxWallet(BrowserWindowInterface* browser);
void ShowCruxWalletTxNotificationUrl(BrowserWindowInterface* browser,
                                      GURL url);
void ShowCruxWalletAccountCreation(BrowserWindowInterface* browser,
                                    std::string_view coin_name);
#endif
void ShowExtensionSettings(BrowserWindowInterface* browser);
void ShowSync(BrowserWindowInterface* browser);
void ShowCruxNewsConfigure(BrowserWindowInterface* browser);
void ShowShortcutsPage(BrowserWindowInterface* browser);
#if BUILDFLAG(ENABLE_CRUX_TALK)
void ShowCruxTalk(BrowserWindowInterface* browser);
#endif
#if BUILDFLAG(ENABLE_AI_CHAT)
void ShowFullpageChat(BrowserWindowInterface* browser);
#endif

void ShowAppsPage(BrowserWindowInterface* browser);

}  // namespace crux

#endif  // CRUX_BROWSER_UI_CRUX_PAGES_H_

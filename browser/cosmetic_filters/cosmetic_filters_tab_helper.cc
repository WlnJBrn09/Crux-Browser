// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/cosmetic_filters/cosmetic_filters_tab_helper.h"

#include <string_view>
#include <utility>

#include "base/check.h"
#include "base/strings/string_util.h"
#include "base/strings/utf_string_conversions.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/components/crux_shields/core/browser/ad_block_service.h"
#include "crux/grit/crux_generated_resources.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "third_party/blink/public/common/associated_interfaces/associated_interface_provider.h"
#include "ui/base/l10n/l10n_util.h"

#if !BUILDFLAG(IS_ANDROID)
#include "base/feature_list.h"
#include "crux/browser/crux_shields/crux_shields_tab_helper.h"
#include "crux/browser/ui/crux_pages.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/components/crux_shields/core/common/features.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"  // nogncheck
#include "chrome/browser/ui/color/chrome_color_id.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "components/tabs/public/tab_interface.h"
#include "ui/color/color_provider.h"
#else
#include "crux/browser/android/cosmetic_filters/cosmetic_filters_utils.h"
#include "chrome/browser/flags/android/chrome_session_state.h"
#endif  // !BUILDFLAG(IS_ANDROID)

namespace cosmetic_filters {

namespace {

bool IsValidFilterText(std::string_view selector) {
  if (!base::IsStringUTF8(selector)) {
    return false;
  }

  // The filter text comes from a renderer. Element-picker selectors are
  // short; cap the length so this interface cannot be used to stuff the
  // user filter list with unbounded junk.
  static constexpr size_t kMaxCosmeticFilterLength = 2048;
  if (selector.size() > kMaxCosmeticFilterLength) {
    return false;
  }

  // The rules are parsed by adblock-rust via lines() method.
  // The method checks a newline byte (the 0xA byte) or CRLF (0xD, 0xA bytes).
  // https://doc.rust-lang.org/stable/std/io/trait.BufRead.html#method.lines
  // Reject CR as well as LF so a single Mojo call can never smuggle in
  // additional filter lines beyond the one host-pinned rule built below.
  if (selector.contains('\n') || selector.contains('\r')) {
    return false;
  }

  return true;
}
}  // namespace

// static
void CosmeticFiltersTabHelper::LaunchContentPicker(
    content::WebContents* web_contents) {
  CosmeticFiltersTabHelper::CreateForWebContents(web_contents);
  if (auto* main_rfh = web_contents->GetPrimaryMainFrame()) {
    mojo::AssociatedRemote<mojom::CosmeticFiltersAgent> cosmetic_filter_agent;
    main_rfh->GetRemoteAssociatedInterfaces()->GetInterface(
        &cosmetic_filter_agent);
    cosmetic_filter_agent->LaunchContentPicker();
  }
}

// static
void CosmeticFiltersTabHelper::BindCosmeticFiltersHandler(
    content::RenderFrameHost* rfh,
    mojo::PendingAssociatedReceiver<mojom::CosmeticFiltersHandler> receiver) {
  auto* web_contents = content::WebContents::FromRenderFrameHost(rfh);
  if (!web_contents) {
    return;
  }
  CosmeticFiltersTabHelper::CreateForWebContents(web_contents);
  if (auto* tab_helper =
          CosmeticFiltersTabHelper::FromWebContents(web_contents)) {
    tab_helper->receivers_.Bind(rfh, std::move(receiver));
  }
}

void CosmeticFiltersTabHelper::AddSiteCosmeticFilter(
    const std::string& filter) {
  // `filter` doesn't have a host, because we don't trust a renderer process.
  // Instead, we calculate and add the host explicitly here.
  const auto& sender_rfh = receivers_.CurrentTargetFrame();
  if (IsValidFilterText(filter)) {
    const auto host = sender_rfh.GetLastCommittedOrigin().host();
    g_crux_browser_process->ad_block_service()->AddUserCosmeticFilter(
        host + "##" + filter);
  }
}

void CosmeticFiltersTabHelper::ManageCustomFilters() {
#if !BUILDFLAG(IS_ANDROID)
  auto* tab_interface =
      tabs::TabInterface::MaybeGetFromContents(&GetWebContents());
  if (!tab_interface) {
    return;
  }
  auto* browser_window_interface = tab_interface->GetBrowserWindowInterface();
  if (!browser_window_interface) {
    return;
  }
  crux::ShowCruxAdblock(browser_window_interface);
#else   // !BUILDFLAG(IS_ANDROID)
  ShowCustomFilterSettings();
#endif  // !BUILDFLAG(IS_ANDROID)
}

void CosmeticFiltersTabHelper::GetElementPickerThemeInfo(
    GetElementPickerThemeInfoCallback callback) {
#if !BUILDFLAG(IS_ANDROID)
  auto& color_provider = GetWebContents().GetColorProvider();
  std::move(callback).Run(
      GetWebContents().GetColorMode() == ui::ColorProviderKey::ColorMode::kDark,
      color_provider.GetColor(kColorSidePanelBadgeBackground));
#else   // !BUILDFLAG(IS_ANDROID)
  const auto dark_mode_state = chrome::android::GetDarkModeState();
  std::move(callback).Run(
      dark_mode_state == chrome::android::DarkModeState::kDarkModeSystem ||
          dark_mode_state == chrome::android::DarkModeState::kDarkModeApp,
      GetThemeBackgroundColor());
#endif  // !BUILDFLAG(IS_ANDROID)
}

void CosmeticFiltersTabHelper::GetElementPickerLocalizedTexts(
    GetElementPickerLocalizedTextsCallback callback) {
  auto localization_data = mojom::ElementPickerLocalization::New(
      base::UTF16ToUTF8(l10n_util::GetStringUTF16(
          IDS_CRUX_ELEMENT_PICKER_CREATE_BTN_ENABLED_LABEL)),
      base::UTF16ToUTF8(l10n_util::GetStringUTF16(
          IDS_CRUX_ELEMENT_PICKER_CREATE_BTN_DISABLED_LABEL)),
      base::UTF16ToUTF8(
          l10n_util::GetStringUTF16(IDS_CRUX_ELEMENT_PICKER_MANAGE_BTN_LABEL)),
      base::UTF16ToUTF8(l10n_util::GetStringUTF16(
          IDS_CRUX_ELEMENT_PICKER_SHOW_RULES_BTN_LABEL)),
      base::UTF16ToUTF8(l10n_util::GetStringUTF16(
          IDS_CRUX_ELEMENT_PICKER_HIDE_RULES_BTN_LABEL)),
      base::UTF16ToUTF8(
          l10n_util::GetStringUTF16(IDS_CRUX_ELEMENT_PICKER_QUIT_BTN_LABEL)));
  std::move(callback).Run(std::move(localization_data));
}

CosmeticFiltersTabHelper::CosmeticFiltersTabHelper(
    content::WebContents* web_contents)
    : content::WebContentsUserData<CosmeticFiltersTabHelper>(*web_contents),
      receivers_(web_contents, this) {}

CosmeticFiltersTabHelper::~CosmeticFiltersTabHelper() = default;

WEB_CONTENTS_USER_DATA_KEY_IMPL(CosmeticFiltersTabHelper);
}  // namespace cosmetic_filters

#if !BUILDFLAG(IS_ANDROID)
namespace crux {

void LaunchContentPicker(BrowserWindowInterface* browser) {
  if (!browser) {
    return;
  }

  if (!base::FeatureList::IsEnabled(
          crux_shields::features::kCruxShieldsElementPicker)) {
    return;
  }

  auto* contents = browser->GetTabStripModel()->GetActiveWebContents();
  if (!contents) {
    return;
  }

  // The element picker only works on http(s) pages.
  if (!contents->GetLastCommittedURL().SchemeIsHTTPOrHTTPS()) {
    return;
  }

  // Element blocking requires Shields (and ad blocking) to be enabled.
  auto* shields = crux_shields::CruxShieldsTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(contents));
  if (!shields || !shields->IsCruxShieldsEnabled() ||
      shields->GetAdBlockMode() == crux_shields::mojom::AdBlockMode::ALLOW) {
    return;
  }

  // Respect the "allow element blocking in private windows" setting.
  if (browser->GetProfile()->IsOffTheRecord() &&
      !shields->GetAllowElementBlockerInPrivateModeEnabled()) {
    return;
  }

  cosmetic_filters::CosmeticFiltersTabHelper::LaunchContentPicker(contents);
}

}  // namespace crux
#endif  // !BUILDFLAG(IS_ANDROID)

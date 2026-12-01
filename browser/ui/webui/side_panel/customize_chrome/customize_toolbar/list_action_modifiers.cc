// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/list_action_modifiers.h"

#include <utility>
#include <vector>

#include "base/check_is_test.h"
#include "base/containers/fixed_flat_set.h"
#include "base/strings/utf_string_conversions.h"
#include "crux/browser/ui/screenshot/features.h"
#include "crux/browser/ui/tabs/crux_tab_prefs.h"
#include "crux/browser/ui/webui/side_panel/customize_chrome/customize_toolbar/crux_action.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/sharing_hub/sharing_hub_features.h"
#include "chrome/browser/ui/webui/util/image_util.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "components/user_prefs/user_prefs.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/web_contents.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/models/image_model.h"
#include "ui/color/color_provider.h"
#include "ui/display/screen.h"
#include "ui/gfx/image/image_skia.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/utils.h"
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
#include "crux/browser/crux_rewards/rewards_util.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/pref_names.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/crux_vpn/vpn_utils.h"
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/browser/crux_wallet/crux_wallet_context_utils.h"
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#endif

namespace customize_chrome {

namespace {

void AddActionsForAddressBarCategory(Profile* profile,
                                     std::vector<CruxAction>& crux_actions) {
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  if (crux_rewards::IsSupportedForProfile(profile)) {
    crux_actions.push_back(kShowReward);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_REWARDS)

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  if (!profile->GetPrefs()->GetBoolean(
          crux_news::prefs::kCruxNewsDisabledByPolicy)) {
    crux_actions.push_back(kShowCruxNews);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

  // PWA install button is always available (pref controls visibility)
  crux_actions.push_back(kShowPwaInstallAction);
}

}  // namespace

using side_panel::customize_chrome::mojom::ActionId;
using side_panel::customize_chrome::mojom::ActionPtr;
using side_panel::customize_chrome::mojom::Category;
using side_panel::customize_chrome::mojom::CategoryId;
using side_panel::customize_chrome::mojom::CategoryPtr;

std::vector<CategoryPtr> AppendCruxSpecificCategories(
    content::WebContents* web_contents,
    std::vector<CategoryPtr> categories) {
  if (!web_contents) {
    return categories;
  }

  // Add a new "Address bar" category.
  std::vector<CruxAction> crux_actions;
  AddActionsForAddressBarCategory(
      Profile::FromBrowserContext(web_contents->GetBrowserContext()),
      crux_actions);
  if (crux_actions.empty()) {
    // In case we don't have any Crux actions for Address bar category, we
    // don't need to add the category.
    return categories;
  }

  categories.push_back(Category::New(
      CategoryId::kAddressBar,
      l10n_util::GetStringUTF8(IDS_CUSTOMIZE_TOOLBAR_CATEGORY_ADDRESS_BAR)));
  return categories;
}

std::vector<ActionPtr> FilterUnsupportedChromiumActions(
    std::vector<ActionPtr> actions) {
  // Filter out unsupported Chromium actions.
  std::erase_if(actions, [](const ActionPtr& action) -> bool {
#if BUILDFLAG(ENABLE_SPEEDREADER)
    if (action->id == ActionId::kShowReadAnything) {
      return base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature);
    }
#endif  // BUILDFLAG(ENABLE_SPEEDREADER)
    static constexpr auto kUnsupportedChromiumActions =
        base::MakeFixedFlatSet<ActionId>({
            ActionId::kShowPaymentMethods,
            ActionId::kShowTranslate,
            ActionId::kShowReadAnything,
            ActionId::kShowAddresses,
        });
    return kUnsupportedChromiumActions.contains(action->id);
  });
  return actions;
}

std::vector<ActionPtr> ApplyCruxSpecificModifications(
    content::WebContents* web_contents,
    std::vector<ActionPtr> actions) {
  using side_panel::customize_chrome::mojom::Action;
  using side_panel::customize_chrome::mojom::CategoryId;
  if (!web_contents) {
    return actions;
  }

  // ### Note that upstream changes or shutting down could make some of the
  // actions invalid. In that case, we just skip the modification.

  // 1. Move an existing Chromium actions to where we want them to be.
  // Find kTabSearch action and move it to after kNewIncognitoWindow.
  auto get_action_id = [](const ActionPtr& action) { return action->id; };
  {
    auto tab_search_it =
        std::ranges::find(actions, ActionId::kTabSearch, get_action_id);
    auto incognito_action_it = std::ranges::find(
        actions, ActionId::kNewIncognitoWindow, get_action_id);
    if (tab_search_it != actions.end() &&
        incognito_action_it != actions.end()) {
      auto tab_search_action = std::move(*tab_search_it);
      tab_search_action->category = CategoryId::kNavigation;
      actions.erase(tab_search_it);
      actions.insert(incognito_action_it + 1, std::move(tab_search_action));
    }
  }

  // 2. Update icons/strings for existing actions.
  const auto& cp = web_contents->GetColorProvider();

  float scale_factor = 1.0f;
  if (auto* screen = display::Screen::Get()) {
    scale_factor =
        screen->GetDisplayNearestWindow(web_contents->GetTopLevelNativeWindow())
            .device_scale_factor();
  } else {
    CHECK_IS_TEST();
  }

  auto get_icon_url = [&cp, scale_factor](const gfx::VectorIcon& icon) {
    return GURL(webui::EncodePNGAndMakeDataURI(
        ui::ImageModel::FromVectorIcon(icon, ui::kColorSysOnSurface)
            .Rasterize(&cp),
        scale_factor));
  };

  if (auto new_incognito_window_it = std::ranges::find(
          actions, ActionId::kNewIncognitoWindow, get_action_id);
      new_incognito_window_it != actions.end()) {
    (*new_incognito_window_it)->icon_url =
        get_icon_url(kLeoProductPrivateWindowIcon);
  }

  if (auto bookmark_panel_it =
          std::ranges::find(actions, ActionId::kShowBookmarks, get_action_id);
      bookmark_panel_it != actions.end()) {
    (*bookmark_panel_it)->display_name =
        l10n_util::GetStringUTF8(IDS_CUSTOMIZE_TOOLBAR_TOGGLE_BOOKMARKS_PANEL);
  }

  if (auto task_manager_it =
          std::ranges::find(actions, ActionId::kTaskManager, get_action_id);
      task_manager_it != actions.end()) {
    (*task_manager_it)->icon_url = get_icon_url(kLeoWindowTaskManagerIcon);
  }

  if (auto read_anything_it = std::ranges::find(
          actions, ActionId::kShowReadAnything, get_action_id);
      read_anything_it != actions.end()) {
    (*read_anything_it)->icon_url = get_icon_url(kLeoProductSpeedreaderIcon);
  }

  // 3. Add Crux specific actions.
  // Crux specific actions
  // Navigation
  //   kShowAddBookmarkButton,
  //   kShowVerticalTabToggleButtonAction,
  //   kShowSidePanel,
  //   kShowWallet,
  //   kShowAIChat,
  //   kShowVPN,
  //   kShowScreenshot,
  // Address bar
  //   kShowReward
  //   kShowCruxNews
  auto* prefs = user_prefs::UserPrefs::Get(web_contents->GetBrowserContext());
  CHECK(prefs) << "Browser context does not have prefs";

  auto crux_actions = ListCruxSpecificActions(web_contents);

  for (const auto& crux_action : crux_actions) {
    // Find the anchor action. If anchor action is not found, just append to the
    // end of the list.
    auto anchor_it =
        std::ranges::find(actions, crux_action.anchor, get_action_id);

    // Create the new action.
    auto new_action = Action::New(
        crux_action.id,
        base::UTF16ToUTF8(
            l10n_util::GetStringUTF16(crux_action.display_name_resource_id)),
        /*pinned=*/prefs->GetBoolean(crux_action.pref_name),
        /*has_enterprise_controlled_pinned_state=*/false, crux_action.category,
        get_icon_url(crux_action.icon));

    // Insert the new action after the anchor or end of the list.
    actions.insert(anchor_it == actions.end() ? actions.end() : anchor_it + 1,
                   std::move(new_action));
  }

  return actions;
}

std::vector<CruxAction> ListCruxSpecificActions(
    content::WebContents* web_contents) {
  auto* prefs = user_prefs::UserPrefs::Get(web_contents->GetBrowserContext());
  CHECK(prefs) << "Browser context does not have prefs";

  std::vector<CruxAction> crux_actions;
  crux_actions.push_back(kShowAddBookmarkButton);
  if (prefs->GetBoolean(crux_tabs::kVerticalTabsEnabled)) {
    crux_actions.push_back(kShowVerticalTabToggleButtonAction);
  }

  crux_actions.push_back(kShowSidePanelAction);

  // Followings are dynamic actions: anchor to TabSearchButton and append to
  // action list in reverse order.
  if (screenshot::features::IsScreenshotEnabled()) {
    crux_actions.push_back(kShowScreenshotAction);
  }

#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (crux_vpn::IsCruxVPNEnabled(web_contents->GetBrowserContext())) {
    crux_actions.push_back(kShowVPNAction);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_VPN)

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::IsAIChatEnabled(prefs)) {
    crux_actions.push_back(kShowAIChatAction);
  }
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (crux_wallet::IsAllowedForContext(web_contents->GetBrowserContext())) {
    crux_actions.push_back(kShowWalletAction);
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)

  AddActionsForAddressBarCategory(
      Profile::FromBrowserContext(web_contents->GetBrowserContext()),
      crux_actions);

  return crux_actions;
}

}  // namespace customize_chrome

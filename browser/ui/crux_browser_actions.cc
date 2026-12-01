/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_browser_actions.h"

#include "base/check.h"
#include "base/check_deref.h"
#include "base/feature_list.h"
#include "base/functional/callback_helpers.h"
#include "base/types/to_address.h"
#include "crux/browser/ui/browser_commands.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_news/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/crux_wayback_machine/buildflags/buildflags.h"
#include "crux/components/containers/buildflags/buildflags.h"
#include "crux/components/playlist/core/common/buildflags/buildflags.h"
#include "crux/components/psst/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/actions/chrome_action_id.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/side_panel/side_panel_action_callback.h"
#include "chrome/browser/ui/side_panel/side_panel_entry_id.h"
#include "chrome/browser/ui/side_panel/side_panel_entry_key.h"
#include "components/grit/crux_components_strings.h"
#include "ui/actions/actions.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/gfx/vector_icon_types.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/components/crux_news/common/features.h"
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
#include "crux/components/containers/core/common/features.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST)
#include "crux/components/playlist/core/browser/utils.h"
#endif

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/playlist_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_PSST)
#include "crux/components/psst/core/common/features.h"
#include "chrome/browser/ui/page_action/page_action_triggers.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/speedreader_page_action_controller.h"
#include "crux/components/speedreader/common/features.h"
#include "components/tabs/public/tab_interface.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/wayback_machine_page_action_controller.h"
#include "crux/grit/crux_generated_resources.h"
#include "components/tabs/public/tab_interface.h"
#endif

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/onion_location_page_action_controller.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
#include "crux/browser/ui/tabs/public/crux_tab_features.h"
#include "crux/browser/ui/views/page_action/crux_news_page_action_controller.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "chrome/browser/ui/views/frame/toolbar_button_provider.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_WALLET)
#include "crux/components/crux_wallet/browser/crux_wallet_utils.h"
#include "crux/components/crux_wallet/common/features.h"
#endif

namespace {

#if BUILDFLAG(ENABLE_PLAYLIST) || BUILDFLAG(ENABLE_AI_CHAT) || \
    BUILDFLAG(ENABLE_CRUX_NEWS) || BUILDFLAG(ENABLE_CRUX_WALLET)
actions::ActionItem::ActionItemBuilder SidePanelAction(
    SidePanelEntryId id,
    int title_id,
    int tooltip_id,
    const gfx::VectorIcon& icon,
    actions::ActionId action_id,
    BrowserWindowInterface* bwi,
    bool is_pinnable) {
  return actions::ActionItem::Builder(
             CreateToggleSidePanelActionCallback(SidePanelEntryKey(id), bwi))
      .SetActionId(action_id)
      .SetText(l10n_util::GetStringUTF16(title_id))
      .SetTooltipText(l10n_util::GetStringUTF16(tooltip_id))
      .SetImage(ui::ImageModel::FromVectorIcon(icon, ui::kColorIcon))
      .SetProperty(actions::kActionItemPinnableKey, is_pinnable);
}
#endif  // BUILDFLAG(ENABLE_PLAYLIST) || BUILDFLAG(ENABLE_AI_CHAT) ||
        // BUILDFLAG(ENABLE_CRUX_NEWS) || BUILDFLAG(ENABLE_CRUX_WALLET)

}  // namespace

CruxBrowserActions::CruxBrowserActions(BrowserWindowInterface* bwi)
    : BrowserActions(bwi) {}

CruxBrowserActions::~CruxBrowserActions() = default;

void CruxBrowserActions::InitializeBrowserActions() {
  BrowserActions::InitializeBrowserActions();

  BrowserWindowInterface* const bwi = base::to_address(bwi_);

#if BUILDFLAG(ENABLE_PLAYLIST)
  if (playlist::IsPlaylistAllowed(profile_->GetPrefs())) {
    root_action_item_->AddChild(
        SidePanelAction(
            SidePanelEntryId::kPlaylist, IDS_SIDEBAR_PLAYLIST_ITEM_TITLE,
            IDS_SIDEBAR_PLAYLIST_ITEM_TITLE, kLeoProductPlaylistIcon,
            kActionSidePanelShowPlaylist, bwi, true)
            .Build());
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST)

#if BUILDFLAG(ENABLE_PLAYLIST_WEBUI)
  if (bwi->GetType() == BrowserWindowInterface::TYPE_NORMAL &&
      !profile_->IsOffTheRecord() &&
      playlist::IsPlaylistAllowed(profile_->GetPrefs())) {
    root_action_item_->AddChild(
        actions::ActionItem::Builder(
            base::BindRepeating(
                [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                   actions::ActionInvocationContext context) {
                  tabs::CruxTabFeatures* const crux_tab_features =
                      tabs::CruxTabFeatures::FromTabFeatures(
                          bwi->GetActiveTabInterface()->GetTabFeatures());
                  CHECK(crux_tab_features);

                  page_actions::PlaylistPageActionController* const controller =
                      crux_tab_features->playlist_page_action_controller();
                  CHECK(controller);
                  controller->ExecuteAction();
                },
                bwi))
            .SetActionId(kActionShowPlaylistPageAction)
            .SetText(l10n_util::GetStringUTF16(IDS_SIDEBAR_PLAYLIST_ITEM_TITLE))
            .SetTooltipText(
                l10n_util::GetStringUTF16(IDS_SIDEBAR_PLAYLIST_ITEM_TITLE))
            .SetImage(ui::ImageModel::FromVectorIcon(kLeoProductPlaylistAddIcon,
                                                     ui::kColorIcon))
            .SetEnabled(true)
            .Build());
  }
#endif  // BUILDFLAG(ENABLE_PLAYLIST_WEBUI)

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (ai_chat::IsAIChatEnabled(profile_->GetPrefs())) {
    root_action_item_->AddChild(
        SidePanelAction(SidePanelEntryId::kChatUI, IDS_CHAT_UI_TITLE,
                        IDS_CHAT_UI_TITLE, kLeoLeoChatIcon,
                        kActionSidePanelShowChatUI, bwi, true)
            .Build());
  }
#endif

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  if (base::FeatureList::IsEnabled(crux_news::features::kCruxNewsSidebar)) {
    root_action_item_->AddChild(
        SidePanelAction(SidePanelEntryId::kCruxNews, IDS_CRUX_NEWS_TITLE,
                        IDS_CRUX_NEWS_TITLE, kLeoRssIcon,
                        kActionSidePanelShowCruxNews, bwi, true)
            .Build());
  }
#endif

#if BUILDFLAG(ENABLE_CONTAINERS)
  if (base::FeatureList::IsEnabled(containers::features::kContainers)) {
    root_action_item_->AddChild(
        actions::ActionItem::Builder(
            // Safe to bind bwi to the callback because root_action_item_ is
            // going to be destroyed on the base class's destructor while the
            // browser window interface is also member of the base class.
            base::BindRepeating(
                [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                   actions::ActionInvocationContext context) {
                  crux::OpenContainerMenuOnPageActionView(bwi, item);
                },
                bwi))
            .SetActionId(kActionShowPartitionedStorage)
            .SetEnabled(true)
            .Build());
  }
#endif

#if BUILDFLAG(ENABLE_PSST)
  if (!profile_->IsOffTheRecord() &&
      base::FeatureList::IsEnabled(psst::features::kEnablePsst)) {
    root_action_item_->AddChild(
        actions::ActionItem::Builder(
            base::BindRepeating(
                [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                   actions::ActionInvocationContext context) {
                  crux::OpenPsstMenuOnPageActionView(
                      bwi, item,
                      context.GetProperty(
                          page_actions::kCruxPageActionEventFlagKey));
                },
                bwi))
            .SetActionId(kActionShowPsstIcon)
            .SetEnabled(true)
            .Build());
  }
#endif  // BUILDFLAG(ENABLE_PSST)

#if BUILDFLAG(ENABLE_SPEEDREADER)
  if (base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature)) {
    root_action_item_->AddChild(
        actions::ActionItem::Builder(
            base::BindRepeating(
                [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                   actions::ActionInvocationContext context) {
                  tabs::CruxTabFeatures* const crux_tab_features =
                      tabs::CruxTabFeatures::FromTabFeatures(
                          bwi->GetActiveTabInterface()->GetTabFeatures());
                  CHECK(crux_tab_features);

                  page_actions::SpeedreaderPageActionController* const
                      controller = crux_tab_features
                                       ->speedreader_page_action_controller();
                  CHECK(controller);
                  controller->ExecuteAction(context.GetProperty(
                      page_actions::kCruxPageActionEventFlagKey));
                },
                bwi))
            .SetActionId(kActionShowSpeedreader)
            .SetText(l10n_util::GetStringUTF16(
                IDS_SPEEDREADER_ICON_TURN_ON_READER_MODE))
            .SetTooltipText(l10n_util::GetStringUTF16(
                IDS_SPEEDREADER_ICON_TURN_ON_READER_MODE))
            .SetImage(ui::ImageModel::FromVectorIcon(kLeoProductSpeedreaderIcon,
                                                     ui::kColorIcon))
            .SetEnabled(true)
            .Build());
  } else {
    const auto speedreader_icon = ui::ImageModel::FromVectorIcon(
        kLeoProductSpeedreaderIcon, ui::kColorIcon);
    for (actions::ActionId id :
         {kActionSidePanelShowReadAnything, kActionShowReadingModeKeyboard,
          kActionShowReadingModeSidePanel}) {
      if (auto* action = actions::ActionManager::Get().FindAction(
              id, root_action_item_.get())) {
        action->SetImage(speedreader_icon);
      }
    }
  }
#endif  // BUILDFLAG(ENABLE_SPEEDREADER)

#if BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)
  root_action_item_->AddChild(
      actions::ActionItem::Builder(
          base::BindRepeating(
              [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                 actions::ActionInvocationContext context) {
                // This action can also be invoked by an accelerator, so the
                // window may not have an active tab, and that tab may not have
                // a page action controller.
                tabs::TabInterface* const tab = bwi->GetActiveTabInterface();
                if (!tab) {
                  return;
                }

                tabs::CruxTabFeatures* const crux_tab_features =
                    tabs::CruxTabFeatures::FromTabFeatures(
                        tab->GetTabFeatures());
                CHECK(crux_tab_features);

                page_actions::WaybackMachinePageActionController* const
                    controller = crux_tab_features
                                     ->wayback_machine_page_action_controller();
                if (!controller) {
                  return;
                }

                controller->ExecuteAction(item);
              },
              bwi))
          .SetActionId(kActionShowWaybackMachine)
          .SetText(
              l10n_util::GetStringUTF16(IDS_CRUX_WAYBACK_MACHINE_ICON_TOOLTIP))
          .SetTooltipText(
              l10n_util::GetStringUTF16(IDS_CRUX_WAYBACK_MACHINE_ICON_TOOLTIP))
          .SetImage(
              ui::ImageModel::FromVectorIcon(kLeoHistoryIcon, ui::kColorIcon))
          .SetEnabled(true)
          .Build());
#endif  // BUILDFLAG(ENABLE_CRUX_WAYBACK_MACHINE)

#if BUILDFLAG(ENABLE_TOR)
  root_action_item_->AddChild(
      actions::ActionItem::Builder(
          base::BindRepeating(
              [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                 actions::ActionInvocationContext context) {
                tabs::CruxTabFeatures* const crux_tab_features =
                    tabs::CruxTabFeatures::FromTabFeatures(
                        bwi->GetActiveTabInterface()->GetTabFeatures());
                CHECK(crux_tab_features);

                page_actions::OnionLocationPageActionController* const
                    controller = crux_tab_features
                                     ->onion_location_page_action_controller();
                CHECK(controller);
                controller->ExecuteAction();
              },
              bwi))
          .SetActionId(kActionShowOnionLocation)
          .SetEnabled(true)
          .Build());
#endif  // BUILDFLAG(ENABLE_TOR)

#if BUILDFLAG(ENABLE_CRUX_NEWS)
  if (!profile_->IsOffTheRecord()) {
    root_action_item_->AddChild(
        actions::ActionItem::Builder(
            base::BindRepeating(
                [](BrowserWindowInterface* bwi, actions::ActionItem* item,
                   actions::ActionInvocationContext context) {
                  BrowserView& browser_view =
                      CHECK_DEREF(BrowserView::GetBrowserViewForBrowser(bwi));

                  tabs::CruxTabFeatures* const crux_tab_features =
                      tabs::CruxTabFeatures::FromTabFeatures(
                          bwi->GetActiveTabInterface()->GetTabFeatures());
                  CHECK(crux_tab_features);

                  page_actions::CruxNewsPageActionController* const
                      controller = crux_tab_features
                                       ->crux_news_page_action_controller();
                  CHECK(controller);
                  controller->ExecuteAction(
                      browser_view.toolbar_button_provider(), item);
                },
                bwi))
            .SetActionId(kActionShowCruxNews)
            .SetTooltipText(
                l10n_util::GetStringUTF16(IDS_CRUX_NEWS_ACTION_VIEW_TOOLTIP))
            .SetImage(
                ui::ImageModel::FromVectorIcon(kLeoRssIcon, ui::kColorIcon))
            .SetEnabled(true)
            .Build());
  }
#endif  // BUILDFLAG(ENABLE_CRUX_NEWS)

#if BUILDFLAG(ENABLE_CRUX_WALLET)
  if (crux_wallet::IsAllowed(profile_->GetPrefs()) &&
      base::FeatureList::IsEnabled(
          crux_wallet::features::kCruxWalletSidePanel)) {
    root_action_item_->AddChild(
        SidePanelAction(
            SidePanelEntryId::kWallet, IDS_SIDEBAR_WALLET_ITEM_TITLE,
            IDS_SIDEBAR_WALLET_ITEM_TITLE, kLeoCryptoWalletsIcon,
            kActionSidePanelShowWallet, bwi, true)
            .Build());
  }
#endif  // BUILDFLAG(ENABLE_CRUX_WALLET)
}

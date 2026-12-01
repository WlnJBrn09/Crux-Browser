/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/toolbar/crux_app_menu.h"

#include <memory>

#include "base/check.h"
#include "base/check_op.h"
#include "base/debug/crash_logging.h"
#include "base/debug/dump_without_crashing.h"
#include "base/functional/bind.h"
#include "base/logging.h"
#include "base/memory/raw_ptr.h"
#include "base/scoped_observation.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/crux_browser_process.h"
#include "crux/browser/misc_metrics/process_misc_metrics.h"
#include "crux/browser/misc_metrics/profile_misc_metrics_service.h"
#include "crux/browser/misc_metrics/profile_misc_metrics_service_factory.h"
#include "crux/browser/ui/sidebar/sidebar_service_factory.h"
#include "crux/browser/ui/toolbar/crux_app_menu_model.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/misc_metrics/menu_metrics.h"
#include "crux/components/sidebar/browser/sidebar_service.h"
#include "crux/grit/crux_generated_resources.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/toolbar/app_menu_model.h"
#include "chrome/browser/ui/views/toolbar/app_menu.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/base/models/button_menu_item_model.h"
#include "ui/base/models/menu_model.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/gfx/geometry/rounded_corners_f.h"
#include "ui/views/background.h"
#include "ui/views/controls/button/label_button.h"
#include "ui/views/controls/menu/menu_item_view.h"
#include "ui/views/layout/box_layout_view.h"
#include "ui/views/metadata/view_factory.h"
#include "ui/views/view.h"

#if BUILDFLAG(ENABLE_AI_CHAT)
#include "crux/components/ai_chat/core/browser/ai_chat_metrics.h"
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/ui/views/toolbar/crux_vpn_status_label.h"
#include "crux/browser/ui/views/toolbar/crux_vpn_toggle_button.h"
#endif

using views::MenuItemView;

namespace {

constexpr int kBookmarksCommandIdOffset =
    AppMenuModel::kMinBookmarksCommandId - IDC_FIRST_UNBOUNDED_MENU;
constexpr int kTabGroupsCommandIdOffset =
    AppMenuModel::kMinTabGroupsCommandId - IDC_FIRST_UNBOUNDED_MENU;

// Copied from app_menu.cc to dump w/o crashing
bool IsBookmarkCommand(int command_id) {
  return command_id >= IDC_FIRST_UNBOUNDED_MENU &&
         ((command_id - IDC_FIRST_UNBOUNDED_MENU) %
              AppMenuModel::kNumUnboundedMenuTypes ==
          kBookmarksCommandIdOffset);
}

// Copied from app_menu.cc to dump w/o crashing
bool IsTabGroupsCommand(int command_id) {
  return command_id >= IDC_FIRST_UNBOUNDED_MENU &&
         ((command_id - IDC_FIRST_UNBOUNDED_MENU) %
              AppMenuModel::kNumUnboundedMenuTypes ==
          kTabGroupsCommandIdOffset);
}

// A button that resides inside menu item.
class SidebarShowOptionInMenuButton : public views::LabelButton,
                                      sidebar::SidebarService::Observer {
  METADATA_HEADER(SidebarShowOptionInMenuButton, views::LabelButton)
 public:
  SidebarShowOptionInMenuButton(CruxAppMenu* app_menu,
                                ui::ButtonMenuItemModel* model,
                                int index);
  ~SidebarShowOptionInMenuButton() override = default;

  // sidebar::SidebarService::Observer:
  void OnShowSidebarOptionChanged(
      sidebar::SidebarService::ShowSidebarOption option) override;

 private:
  void UpdateBackground();

  sidebar::SidebarService::ShowSidebarOption show_option_;
  bool is_active_option_ = false;
  raw_ptr<CruxAppMenu> app_menu_;

  base::ScopedObservation<sidebar::SidebarService,
                          sidebar::SidebarService::Observer>
      sidebar_service_observation_{this};
};

SidebarShowOptionInMenuButton::SidebarShowOptionInMenuButton(
    CruxAppMenu* app_menu,
    ui::ButtonMenuItemModel* model,
    int index)
    : LabelButton(
          base::BindRepeating([](ui::ButtonMenuItemModel* model,
                                 int index) { model->ActivatedAt(index); },
                              model,
                              index),
          model->GetLabelAt(index)),
      show_option_(CruxAppMenuModel::ConvertIDCToSidebarShowOptions(
          model->GetCommandIdAt(index))),
      app_menu_(app_menu) {
  SetFocusBehavior(FocusBehavior::ALWAYS);

  auto* service = sidebar::SidebarServiceFactory::GetForProfile(
      app_menu_->browser()->GetProfile());
  CHECK(service);

  sidebar_service_observation_.Observe(service);
  OnShowSidebarOptionChanged(service->GetSidebarShowOption());
}

void SidebarShowOptionInMenuButton::UpdateBackground() {
  if (is_active_option_) {
    SetBackground(views::CreateRoundedRectBackground(
        nala::kColorButtonBackground, gfx::RoundedCornersF(2.0f),
        gfx::Insets(2)));
  } else {
    SetBackground(app_menu_->CreateInMenuButtonBackgroundWithLeadingBorder());
  }
}

void SidebarShowOptionInMenuButton::OnShowSidebarOptionChanged(
    sidebar::SidebarService::ShowSidebarOption option) {
  is_active_option_ = option == show_option_;
  SetEnabledTextColors(is_active_option_ ? std::optional<ui::ColorVariant>(
                                               nala::kColorSchemesOnPrimary)
                                         : std::nullopt);
  UpdateBackground();
}

BEGIN_METADATA(SidebarShowOptionInMenuButton)
END_METADATA

// A view to contain the "sidebar show option" buttons. Each button
// represents an entry in the ui::ButtonMenuModel for the option
class SidebarShowOptionMenu : public views::BoxLayoutView {
  METADATA_HEADER(SidebarShowOptionMenu, views::BoxLayoutView)

 public:
  SidebarShowOptionMenu(CruxAppMenu* app_menu, ui::ButtonMenuItemModel* model);
  ~SidebarShowOptionMenu() override = default;

 private:
  raw_ptr<ui::ButtonMenuItemModel> model_ = nullptr;

  raw_ptr<views::LabelButton> on_button_ = nullptr;
  raw_ptr<views::LabelButton> hover_button_ = nullptr;
  raw_ptr<views::LabelButton> off_button_ = nullptr;
};

BEGIN_METADATA(SidebarShowOptionMenu)
END_METADATA

SidebarShowOptionMenu::SidebarShowOptionMenu(CruxAppMenu* app_menu,
                                             ui::ButtonMenuItemModel* model)
    : model_(model) {
  CHECK_EQ(3u, model->GetItemCount());

  CHECK_EQ(IDC_SIDEBAR_SHOW_OPTION_ALWAYS, model_->GetCommandIdAt(0));
  on_button_ = AddChildView(
      std::make_unique<SidebarShowOptionInMenuButton>(app_menu, model_, 0));

  CHECK_EQ(IDC_SIDEBAR_SHOW_OPTION_MOUSEOVER, model_->GetCommandIdAt(1));
  hover_button_ = AddChildView(
      std::make_unique<SidebarShowOptionInMenuButton>(app_menu, model_, 1));

  CHECK_EQ(IDC_SIDEBAR_SHOW_OPTION_NEVER, model_->GetCommandIdAt(2));
  off_button_ = AddChildView(
      std::make_unique<SidebarShowOptionInMenuButton>(app_menu, model_, 2));
}

}  // namespace

CruxAppMenu::CruxAppMenu(BrowserWindowInterface* browser,
                           ui::MenuModel* model,
                           int run_types,
                           base::RepeatingClosure on_menu_closed_callback)
    : AppMenu(browser, model, run_types, std::move(on_menu_closed_callback)),
      menu_metrics_(
          g_crux_browser_process->process_misc_metrics()->menu_metrics()) {
  DCHECK(menu_metrics_);
  UpdateMenuItemView();
}

CruxAppMenu::~CruxAppMenu() = default;

void CruxAppMenu::RunMenu(views::MenuButtonController* host,
                           ui::mojom::MenuSourceType source_type) {
  AppMenu::RunMenu(host, source_type);
  menu_metrics_->RecordMenuShown();
}

void CruxAppMenu::ExecuteCommand(int command_id, int mouse_event_flags) {
  // Suspect that the entry is null but can't imagine which command causes it.
  // See
  // https://github.com/brave/brave-browser/issues/37862#issuecomment-2078553575
  if (!IsBookmarkCommand(command_id) && !IsTabGroupsCommand(command_id) &&
      command_id != IDC_CREATE_NEW_TAB_GROUP &&
      command_id != AppMenuModel::kEditMenuPlaceholder &&
      command_id != AppMenuModel::kZoomMenuPlaceholder &&
      command_id_to_entry_.find(command_id) == command_id_to_entry_.end()) {
    LOG(ERROR) << __func__ << " entry should exist for " << command_id;
    SCOPED_CRASH_KEY_NUMBER("CruxAppMenu", "command_id", command_id);
    base::debug::DumpWithoutCrashing();
    return;
  }
  AppMenu::ExecuteCommand(command_id, mouse_event_flags);
  RecordMenuUsage(command_id);
}

void CruxAppMenu::OnMenuClosed(views::MenuItemView* menu) {
  if (menu == nullptr) {
    menu_metrics_->RecordMenuDismiss();
  }

  // Don't add any code after this. AppMenu::OnMenuClosed() may execute a
  // deferred command (e.g. IDC_FULLSCREEN) that triggers re-entrant menu
  // destruction via AppMenuButton::CloseMenu(), destroying `this`.
  AppMenu::OnMenuClosed(menu);
}

void CruxAppMenu::RecordMenuUsage(int command_id) {
  misc_metrics::MenuGroup group;

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (command_id == IDC_TOGGLE_AI_CHAT) {
    auto* profile_metrics =
        misc_metrics::ProfileMiscMetricsServiceFactory::GetServiceForContext(
            browser_->GetProfile());
    if (profile_metrics) {
      auto* ai_chat_metrics = profile_metrics->GetAIChatMetrics();
      CHECK(ai_chat_metrics);
      ai_chat_metrics->HandleOpenViaEntryPoint(ai_chat::EntryPoint::kMenuItem);
    }
  }
#endif  // BUILDFLAG(ENABLE_AI_CHAT)

  switch (command_id) {
    case IDC_NEW_WINDOW:
    case IDC_NEW_TAB:
    case IDC_NEW_INCOGNITO_WINDOW:
    case IDC_NEW_OFFTHERECORD_WINDOW_TOR:
    case IDC_OPEN_GUEST_PROFILE:
      group = misc_metrics::MenuGroup::kTabWindow;
      break;
    case IDC_SHOW_CRUX_WALLET:
    case IDC_TOGGLE_AI_CHAT:
    case IDC_OPEN_FULL_PAGE_CHAT:
    case IDC_SHOW_CRUX_SYNC:
    case IDC_SHOW_CRUX_REWARDS:
      group = misc_metrics::MenuGroup::kCruxFeatures;
      break;
    case IDC_SHOW_HISTORY:
    case IDC_MANAGE_EXTENSIONS:
    case IDC_SHOW_BOOKMARK_MANAGER:
    case IDC_BOOKMARK_THIS_TAB:
    case IDC_BOOKMARK_ALL_TABS:
    case IDC_SHOW_BOOKMARK_BAR:
    case IDC_IMPORT_SETTINGS:
    case IDC_OPTIONS:
    case IDC_SHOW_DOWNLOADS:
      group = misc_metrics::MenuGroup::kBrowserViews;
      break;
    default:
      if (command_id >= IDC_FIRST_UNBOUNDED_MENU) {
        group = misc_metrics::MenuGroup::kBrowserViews;
      } else {
        return;
      }
  }
  menu_metrics_->RecordMenuGroupAction(group);
}

void CruxAppMenu::UpdateMenuItemView() {
#if BUILDFLAG(ENABLE_CRUX_VPN)
  CHECK(root_menu_item());
  if (auto* menu_item =
          root_menu_item()->GetMenuItemByID(IDC_TOGGLE_CRUX_VPN)) {
    menu_item->AddChildView(std::make_unique<CruxVPNStatusLabel>(browser_));
    menu_item->AddChildView(std::make_unique<CruxVPNToggleButton>(browser_));
  }
#endif

  if (auto* sidebar_item =
          root_menu_item()->GetMenuItemByID(IDC_SIDEBAR_SHOW_OPTION_MENU)) {
    // Find button model for Sidebar visibility
    size_t i = 0;
    for (; i < model_->GetItemCount(); i++) {
      if (model_->GetCommandIdAt(i) == IDC_SIDEBAR_SHOW_OPTION_MENU) {
        break;
      }
    }
    CHECK_LT(i, model_->GetItemCount());
    auto* sidebar_model = model_->GetButtonMenuItemAt(i);

    // Configure the menu item
    sidebar_item->SetTitle(sidebar_model->label());
    sidebar_item->set_children_use_full_width(true);
    sidebar_item->AddChildView(
        std::make_unique<SidebarShowOptionMenu>(this, sidebar_model));
  }
}

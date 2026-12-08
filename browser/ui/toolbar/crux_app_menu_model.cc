/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/toolbar/crux_app_menu_model.h"

#include <map>
#include <memory>
#include <optional>
#include <string>

#include "base/check.h"
#include "base/check_op.h"
#include "base/memory/raw_ptr.h"
#include "base/notreached.h"
#include "chrome/app/chrome_command_ids.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_attributes_entry.h"
#include "chrome/browser/profiles/profile_attributes_storage.h"
#include "chrome/browser/profiles/profile_manager.h"
#include "chrome/browser/profiles/profile_window.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_window.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/profile_browser_collection.h"
#include "chrome/browser/ui/toolbar/app_menu_model.h"
#include "chrome/browser/ui/ui_features.h"
#include "chrome/grit/branded_strings.h"
#include "chrome/grit/generated_resources.h"
#include "components/grit/crux_components_strings.h"
#include "crux/app/crux_command_ids.h"
#include "crux/browser/ui/toolbar/app_menu_icons.h"
#include "crux/browser/ui/views/autofill/personal_details_dialog.h"
#include "crux/components/ai_chat/core/common/buildflags/buildflags.h"
#include "crux/components/commander/common/buildflags/buildflags.h"
#include "crux/components/speedreader/common/buildflags/buildflags.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "crux/grit/crux_generated_resources.h"
#include "ui/base/accelerators/menu_label_accelerator_util.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/models/button_menu_item_model.h"
#include "ui/base/models/image_model.h"
#include "ui/base/models/menu_separator_types.h"
#include "ui/base/ui_base_features.h"
#include "ui/color/color_id.h"

#if defined(TOOLKIT_VIEWS)
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "crux/browser/ui/sidebar/sidebar_service_factory.h"
#include "crux/browser/ui/sidebar/sidebar_utils.h"
#endif

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/browser/ui/toolbar/crux_vpn_menu_model.h"
#endif

#if BUILDFLAG(ENABLE_COMMANDER)
#include "crux/browser/ui/commander/commander_service.h"
#endif

#if BUILDFLAG(ENABLE_SPEEDREADER)
#include "crux/components/speedreader/common/features.h"
#endif

namespace {

class LocalProfilesMenu : public ui::SimpleMenuModel,
                          public ui::SimpleMenuModel::Delegate {
 public:
  explicit LocalProfilesMenu(Profile* profile)
      : SimpleMenuModel(this),
        current_path_(profile->GetOriginalProfile()->GetPath()) {
    auto* manager = g_browser_process->profile_manager();
    if (!manager) {
      return;
    }
    int command = AppMenuModel::kMinOtherProfileCommandId;
    for (auto* entry : manager->GetProfileAttributesStorage()
                           .GetAllProfilesAttributesSortedByNameWithCheck()) {
      if (entry->IsOmitted()) {
        continue;
      }
      paths_.emplace(command, entry->GetPath());
      AddCheckItem(command++, ui::EscapeMenuLabelAmpersands(entry->GetName()));
      SetIcon(GetItemCount() - 1,
              ui::ImageModel::FromVectorIcon(kLeoUserCircleIcon,
                                             ui::kColorMenuIcon, 16));
    }
  }

 private:
  bool IsCommandIdChecked(int command) const override {
    const auto entry = paths_.find(command);
    return entry != paths_.end() && entry->second == current_path_;
  }
  void ExecuteCommand(int command, int event_flags) override {
    const auto entry = paths_.find(command);
    if (entry != paths_.end()) {
      profiles::SwitchToProfile(entry->second, /*always_create=*/false);
    }
  }
  const base::FilePath current_path_;
  std::map<int, base::FilePath> paths_;
};

struct MenuEntry {
  int command;
  std::u16string label;
  ui::ImageModel icon;
  raw_ptr<ui::MenuModel> submenu;
  raw_ptr<ui::ButtonMenuItemModel> buttons;
  ui::ElementIdentifier element;
};

class CruxHelpMenuModel : public ui::SimpleMenuModel {
 public:
  explicit CruxHelpMenuModel(ui::SimpleMenuModel::Delegate* delegate)
      : SimpleMenuModel(delegate) {
    Build();
  }
  CruxHelpMenuModel(const CruxHelpMenuModel&) = delete;
  CruxHelpMenuModel& operator=(const CruxHelpMenuModel&) = delete;
  ~CruxHelpMenuModel() override = default;

 private:
  void Build() {
    AddItemWithStringId(IDC_ABOUT, IDS_ABOUT);
    AddItemWithStringId(IDC_HELP_PAGE_VIA_MENU, IDS_HELP_PAGE);
    AddItemWithStringId(IDC_SHOW_CRUX_WEBCOMPAT_REPORTER,
                        IDS_SHOW_CRUX_WEBCOMPAT_REPORTER);
  }
};
}  // namespace
CruxAppMenuModel::CruxAppMenuModel(
    ui::AcceleratorProvider* provider,
    BrowserWindowInterface* browser,
    AppMenuIconController* app_menu_icon_controller,
    AlertMenuItem alert_item)
    : AppMenuModel(provider, browser, app_menu_icon_controller, alert_item) {}

CruxAppMenuModel::~CruxAppMenuModel() = default;

#if defined(TOOLKIT_VIEWS)
// static
sidebar::SidebarService::ShowSidebarOption
CruxAppMenuModel::ConvertIDCToSidebarShowOptions(int id) {
  switch (id) {
    case IDC_SIDEBAR_SHOW_OPTION_ALWAYS:
      return sidebar::SidebarService::ShowSidebarOption::kShowAlways;
    case IDC_SIDEBAR_SHOW_OPTION_MOUSEOVER:
      return sidebar::SidebarService::ShowSidebarOption::kShowOnMouseOver;
    case IDC_SIDEBAR_SHOW_OPTION_NEVER:
      return sidebar::SidebarService::ShowSidebarOption::kShowNever;
    default:
      break;
  }
  NOTREACHED();
}
#endif  // defined(TOOLKIT_VIEWS)

void CruxAppMenuModel::Build() {
  // Customize items after build chromium items.
  // Insert & reorder crux menus based on corresponding commands enable status.
  // If we you want to add/remove from app menu, adjust commands enable status
  // at CruxBrowserCommandController.
  AppMenuModel::Build();

  RemoveUpstreamMenus();
  BuildTabsAndWindowsSection();
  BuildCruxProductsSection();
  BuildBrowserSection();
  BuildMoreToolsSubMenu();
  BuildPasswordsAndAutofillSubmenu();
  BuildHelpSubMenu();
  BuildSaveAndShareSubmenu();
  BuildRequestedMenu();

  ApplyLeoIcons(this);
  ApplyLeoIcons(bookmark_sub_menu_model());

  for (const auto& submenu : sub_menus()) {
    ApplyLeoIcons(submenu.get());
  }

  // TODO(simonhong): apply Nala icons recursively.
  // Can be null in tests.
  if (!bookmark_sub_menu_model()) {
    return;
  }

  if (const auto reading_list_submenu_index =
          bookmark_sub_menu_model()->GetIndexOfCommandId(
              kReadingListMenuPlaceholder)) {
    auto* reading_list_submenu = bookmark_sub_menu_model()->GetSubmenuModelAt(
        *reading_list_submenu_index);
    CHECK(reading_list_submenu);
    ApplyLeoIcons(static_cast<ui::SimpleMenuModel*>(reading_list_submenu));
  }
}

void CruxAppMenuModel::BuildRequestedMenu() {
  std::map<int, MenuEntry> entries;
  for (size_t i = 0; i < GetItemCount(); ++i) {
    if (GetTypeAt(i) != ui::MenuModel::TYPE_SEPARATOR) {
      const int id = GetCommandIdAt(i);
      entries.emplace(
          id, MenuEntry{id, GetLabelAt(i), GetIconAt(i), GetSubmenuModelAt(i),
                        GetButtonMenuItemAt(i), GetElementIdentifierAt(i)});
    }
  }
  Clear();
  const auto append = [&](int id) {
    const auto it = entries.find(id);
    if (it == entries.end()) {
      return;
    }
    const auto& entry = it->second;
    if (entry.submenu) {
      AddSubMenuWithIcon(id, entry.label, entry.submenu, entry.icon);
    } else if (entry.buttons) {
      AddButtonItem(id, entry.buttons);
    } else {
      AddItemWithIcon(id, entry.label, entry.icon);
    }
    SetElementIdentifierAt(GetItemCount() - 1, entry.element);
  };

  sub_menus().push_back(
      std::make_unique<LocalProfilesMenu>(browser()->GetProfile()));
  AddSubMenuWithStringId(kProfileMenuPlaceholder,
                         IDS_SETTINGS_CRUX_PROFILES_TITLE,
                         sub_menus().back().get());
  AddItemWithStringId(IDC_OPEN_GUEST_PROFILE, IDS_CRUX_APP_MENU_GUEST);
  AddItemWithStringId(IDC_MANAGE_CHROME_PROFILES,
                      IDS_CRUX_APP_MENU_MANAGE_PROFILES);
  AddSeparator(ui::NORMAL_SEPARATOR);
  append(IDC_NEW_TAB);
  if (auto index = GetIndexOfCommandId(IDC_NEW_TAB)) {
    SetLabel(*index, l10n_util::GetStringUTF16(IDS_NEW_TAB));
  }
  append(IDC_NEW_INCOGNITO_WINDOW);
  if (auto index = GetIndexOfCommandId(IDC_NEW_INCOGNITO_WINDOW)) {
    SetLabel(*index, l10n_util::GetStringUTF16(IDS_CRUX_APP_MENU_PRIVATE_TAB));
  }
  AddSeparator(ui::NORMAL_SEPARATOR);
  AddItemWithStringId(IDC_SHOW_TAB_LAYOUT_MENU, IDS_CRUX_APP_MENU_TAB_LAYOUT);
  AddItemWithStringId(IDC_SHOW_CRUX_MOUSE_SETTINGS,
                      IDS_SETTINGS_CRUX_MOUSE_TITLE);
  AddItemWithStringId(IDC_MANAGE_EXTENSIONS, IDS_EXTENSIONS_SUBMENU);
  AddSeparator(ui::NORMAL_SEPARATOR);
  if (!browser()->GetProfile()->IsGuestSession()) {
    auto autofill = std::make_unique<ui::SimpleMenuModel>(this);
    autofill->AddItemWithStringId(IDC_EDIT_PERSONAL_DETAILS,
                                  IDS_CRUX_PERSONAL_DETAILS);
    autofill->AddItemWithStringId(IDC_FILL_PERSONAL_DETAILS,
                                  IDS_CRUX_FILL_PERSONAL_DETAILS);
    autofill->AddItemWithStringId(IDC_SHOW_PASSWORD_MANAGER,
                                  IDS_CRUX_ACCOUNTS_AND_PASSWORDS);
    ApplyLeoIcons(autofill.get());
    AddSubMenuWithStringId(kPasswordsAndAutofillMenuPlaceholder,
                           IDS_CRUX_APP_MENU_AUTOFILL, autofill.get());
    sub_menus().push_back(std::move(autofill));
  }
  append(kRecentTabsMenuPlaceholder);
  append(kBookmarksMenuPlaceholder);
  if (auto index = GetIndexOfCommandId(kBookmarksMenuPlaceholder)) {
    SetLabel(*index, l10n_util::GetStringUTF16(IDS_CRUX_APP_MENU_BOOKMARKS));
  }
  append(IDC_SHOW_DOWNLOADS);
  AddSeparator(ui::NORMAL_SEPARATOR);
  append(kZoomMenuPlaceholder);
  AddSeparator(ui::NORMAL_SEPARATOR);
  append(IDC_PRINT);
  append(kSaveAndShareMenuPlaceholder);
  AddItemWithStringId(IDC_FIND, IDS_FIND);
  AddSeparator(ui::NORMAL_SEPARATOR);
  append(IDC_OPTIONS);
}

void CruxAppMenuModel::BuildPasswordsAndAutofillSubmenu() {
  if (!GetIndexOfCommandId(kPasswordsAndAutofillMenuPlaceholder)) {
    return;
  }

  auto* autofill_menu_model =
      static_cast<ui::SimpleMenuModel*>(GetSubmenuModelAt(
          GetIndexOfCommandId(kPasswordsAndAutofillMenuPlaceholder).value()));
  CHECK(autofill_menu_model);

  if (IsCommandIdEnabled(IDC_SHOW_IDENTITY_DOCS)) {
    autofill_menu_model->RemoveItemAt(
        autofill_menu_model->GetIndexOfCommandId(IDC_SHOW_IDENTITY_DOCS)
            .value());
  }

  if (IsCommandIdEnabled(IDC_SHOW_TRAVEL)) {
    autofill_menu_model->RemoveItemAt(
        autofill_menu_model->GetIndexOfCommandId(IDC_SHOW_TRAVEL).value());
  }

  if (IsCommandIdEnabled(IDC_SHOW_EMAIL_ALIASES)) {
    const auto index =
        autofill_menu_model->GetIndexOfCommandId(IDC_SHOW_PASSWORD_MANAGER);
    CHECK(index);

    autofill_menu_model->InsertItemWithStringIdAt(
        *index + 1, IDC_SHOW_EMAIL_ALIASES, IDS_SHOW_EMAIL_ALIASES);
  }
}

void CruxAppMenuModel::BuildTabsAndWindowsSection() {
  if (IsCommandIdEnabled(IDC_NEW_TOR_CONNECTION_FOR_SITE)) {
    InsertItemWithStringIdAt(GetIndexOfCommandId(IDC_NEW_WINDOW).value(),
                             IDC_NEW_TOR_CONNECTION_FOR_SITE,
                             IDS_NEW_TOR_CONNECTION_FOR_SITE);
  }

  if (IsCommandIdEnabled(IDC_NEW_OFFTHERECORD_WINDOW_TOR)) {
    InsertItemWithStringIdAt(
        GetIndexOfCommandId(IDC_NEW_INCOGNITO_WINDOW).value() + 1,
        IDC_NEW_OFFTHERECORD_WINDOW_TOR, IDS_NEW_OFFTHERECORD_WINDOW_TOR);
  }
}

void CruxAppMenuModel::BuildCruxProductsSection() {
  // Needs to add separator as this section is crux specific section.
  bool need_separator = false;

#if BUILDFLAG(ENABLE_AI_CHAT)
  if (IsCommandIdEnabled(IDC_TOGGLE_AI_CHAT)) {
    InsertItemWithStringIdAt(GetNextIndexOfCruxProductsSection(),
                             IDC_TOGGLE_AI_CHAT, IDS_TOGGLE_AI_CHAT);
    need_separator = true;
  }
#endif

  if (IsCommandIdEnabled(IDC_SHOW_CRUX_WALLET)) {
    InsertItemWithStringIdAt(GetNextIndexOfCruxProductsSection(),
                             IDC_SHOW_CRUX_WALLET, IDS_SHOW_CRUX_WALLET);
    need_separator = true;
  }

#if BUILDFLAG(ENABLE_CRUX_VPN)
  if (IsCommandIdEnabled(IDC_CRUX_VPN_MENU)) {
    sub_menus().push_back(std::make_unique<CruxVPNMenuModel>(
        browser(), browser()->GetProfile()->GetPrefs()));
    InsertSubMenuWithStringIdAt(GetNextIndexOfCruxProductsSection(),
                                IDC_CRUX_VPN_MENU, IDS_CRUX_VPN_MENU,
                                sub_menus().back().get());
    need_separator = true;
  } else if (IsCommandIdEnabled(IDC_SHOW_CRUX_VPN_PANEL)) {
    InsertItemWithStringIdAt(GetNextIndexOfCruxProductsSection(),
                             IDC_SHOW_CRUX_VPN_PANEL, IDS_CRUX_VPN_MENU);
    need_separator = true;
  }
#endif

#if defined(TOOLKIT_VIEWS)
  if (sidebar::CanUseSidebar(browser())) {
    auto index = GetNextIndexOfCruxProductsSection();
    // Remove above separator as sidebar will add its top & bottom
    // separator.
    // If |need_separator| is false, there is no item after window section
    // entry and separator. In this case, need to remove that separator because
    // we will add different type of separators around sidebar menu entry.
    if (!need_separator) {
      RemoveItemAt(index - 1);
      index--;
    }

    // Don't need finish this section with more separator as
    // we'll add another separators around sidebar menu entry below.
    need_separator = false;

    sidebar_show_option_model_ = std::make_unique<ui::ButtonMenuItemModel>(
        IDS_APP_MENU_SIDEBAR_TITLE, this);

    sidebar_show_option_model_->AddGroupItemWithStringId(
        IDC_SIDEBAR_SHOW_OPTION_ALWAYS, IDS_APP_MENU_SIDEBAR_ON);
    sidebar_show_option_model_->AddGroupItemWithStringId(
        IDC_SIDEBAR_SHOW_OPTION_MOUSEOVER, IDS_APP_MENU_SIDEBAR_HOVER);
    sidebar_show_option_model_->AddGroupItemWithStringId(
        IDC_SIDEBAR_SHOW_OPTION_NEVER, IDS_APP_MENU_SIDEBAR_OFF);

    // Add additional spacing because LOWER|UPPER separator has more narrow
    // spacing then normal separator.
    InsertSeparatorAt(index++, ui::SPACING_SEPARATOR);
    InsertSeparatorAt(index++, ui::LOWER_SEPARATOR);
    AddButtonItemAt(IDC_SIDEBAR_SHOW_OPTION_MENU,
                    sidebar_show_option_model_.get(),
                    static_cast<size_t>(index++));
    InsertSeparatorAt(index++, ui::UPPER_SEPARATOR);
    InsertSeparatorAt(index, ui::SPACING_SEPARATOR);
  }
#endif
  if (need_separator) {
    InsertSeparatorAt(GetNextIndexOfCruxProductsSection(),
                      ui::NORMAL_SEPARATOR);
  }
}

void CruxAppMenuModel::BuildBrowserSection() {
  // The items are currently arranged as
  // History
  // Downloads
  // Bookmarks
  // ...
  // Extensions (from more tools sub menu)
  // and we want to rearrange to
  // History
  // Bookmarks
  // Downloads
  // Extensions
  std::optional<size_t> bookmark_item_index =
      GetIndexOfCommandId(kBookmarksMenuPlaceholder);

  // If bookmark is not used, we don't need to adjust download item.
  if (bookmark_item_index.has_value()) {
    // Place download menu under bookmark.
    DCHECK(IsCommandIdEnabled(IDC_SHOW_DOWNLOADS));
    RemoveItemAt(GetIndexOfCommandId(IDC_SHOW_DOWNLOADS).value());
    InsertItemWithStringIdAt(bookmark_item_index.value(), IDC_SHOW_DOWNLOADS,
                             IDS_SHOW_DOWNLOADS);
  }
}

void CruxAppMenuModel::BuildMoreToolsSubMenu() {
  ui::SimpleMenuModel* more_tools_menu_model =
      static_cast<ui::SimpleMenuModel*>(GetSubmenuModelAt(
          GetIndexOfCommandId(kMoreToolsMenuPlaceholder).value()));
  DCHECK(more_tools_menu_model);

  size_t next_target_index = 0;
  bool need_separator = false;

  // Create New Profile
  if (IsCommandIdEnabled(IDC_ADD_NEW_PROFILE)) {
    more_tools_menu_model->InsertItemWithStringIdAt(
        next_target_index++, IDC_ADD_NEW_PROFILE, IDS_ADD_NEW_PROFILE);
    need_separator = true;
  }

  // Open Guest Window
  if (IsCommandIdEnabled(IDC_OPEN_GUEST_PROFILE)) {
    more_tools_menu_model->InsertItemWithStringIdAt(
        next_target_index++, IDC_OPEN_GUEST_PROFILE, IDS_OPEN_GUEST_PROFILE);
    need_separator = true;
  }

  if (need_separator) {
    more_tools_menu_model->InsertSeparatorAt(next_target_index++,
                                             ui::NORMAL_SEPARATOR);
    need_separator = false;
  }

  // Insert sync menu
  if (IsCommandIdEnabled(IDC_SHOW_CRUX_SYNC)) {
    more_tools_menu_model->InsertItemWithStringIdAt(
        next_target_index++, IDC_SHOW_CRUX_SYNC, IDS_SHOW_CRUX_SYNC);
    need_separator = true;
  }

  if (need_separator) {
    more_tools_menu_model->InsertSeparatorAt(next_target_index++,
                                             ui::NORMAL_SEPARATOR);
    need_separator = false;
  }

  if (!browser()->GetProfile()->IsOffTheRecord()) {
    if (auto index =
            more_tools_menu_model->GetIndexOfCommandId(IDC_NAME_WINDOW)) {
      more_tools_menu_model->InsertItemWithStringIdAt(
          *index + 1, IDC_SHOW_APPS_PAGE, IDS_IDC_SHOW_APPS_PAGE);
    }
  }

#if BUILDFLAG(ENABLE_COMMANDER)
  if (auto index =
          more_tools_menu_model->GetIndexOfCommandId(IDC_NAME_WINDOW)) {
    if (commander::IsEnabled()) {
      more_tools_menu_model->InsertItemWithStringIdAt(*index + 1, IDC_COMMANDER,
                                                      IDS_IDC_COMMANDER);
    }
  }
#endif

  if (auto index = more_tools_menu_model->GetIndexOfCommandId(
          IDC_TASK_MANAGER_APP_MENU)) {
    more_tools_menu_model->InsertItemWithStringIdAt(*index, IDC_DEV_TOOLS,
                                                    IDS_DEV_TOOLS);
  }
}

void CruxAppMenuModel::BuildHelpSubMenu() {
  // Put help sub menu above the settings menu.
  if (const auto index = GetIndexOfCommandId(IDC_OPTIONS)) {
    sub_menus().push_back(std::make_unique<CruxHelpMenuModel>(this));
    InsertSubMenuWithStringIdAt(*index, kHelpMenuPlaceholder, IDS_HELP_MENU,
                                sub_menus().back().get());
  }
}

void CruxAppMenuModel::BuildSaveAndShareSubmenu() {
  ui::SimpleMenuModel* save_and_share_model =
      static_cast<ui::SimpleMenuModel*>(GetSubmenuModelAt(
          GetIndexOfCommandId(kSaveAndShareMenuPlaceholder).value()));
  CHECK(save_and_share_model);

  // Find the Save Page As... menu item.
  auto save_page_index =
      save_and_share_model->GetIndexOfCommandId(IDC_SAVE_PAGE);
  if (!save_page_index.has_value()) {
    return;
  }

  // Calculate the new insert index - right after Save Page As...
  // Note: screenshot_index might have changed after removal, so we recalculate.
  auto new_save_page_index =
      save_and_share_model->GetIndexOfCommandId(IDC_SAVE_PAGE);
  size_t insert_index = new_save_page_index.value_or(0) + 1;

  // Re-add the Screenshot menu item with the SAME command ID
  // (IDC_SHARING_HUB_SCREENSHOT) but it will be handled by our new logic in
  // IsCommandIdEnabled and ExecuteCommand
  save_and_share_model->InsertItemWithStringIdAt(
      insert_index, IDC_SHARING_HUB_SCREENSHOT,
      IDS_SHARING_HUB_SCREENSHOT_LABEL);
}

void CruxAppMenuModel::RemoveUpstreamMenus() {
  ui::SimpleMenuModel* more_tools_model =
      static_cast<ui::SimpleMenuModel*>(GetSubmenuModelAt(
          GetIndexOfCommandId(kMoreToolsMenuPlaceholder).value()));
  DCHECK(more_tools_model);

  {
    // Remove upstream's profile menu. "Add new profile" will be added into more
    // tools sub menu.
    auto index = GetIndexOfCommandId(kProfileMenuPlaceholder);
    CHECK(index);
    RemoveItemAt(*index);

    // Upstream uses spacing separator after profile menu but we don't use
    // profile menu here. Spacing separator just adds unnecessary space.
    if (GetSeparatorTypeAt(*index) == ui::SPACING_SEPARATOR) {
      RemoveItemAt(*index);
    }
  }

  {
    // Remove upstream's translate item, as it's not hooked up to the
    // translation UI in the omnibox
    auto index = GetIndexOfCommandId(IDC_SHOW_TRANSLATE);
    CHECK(index);
    RemoveItemAt(*index);
  }

  // Remove upstream's "Tab groups" menu item, as this functionality is already
  // available in multiple other places
  if (const auto index = GetIndexOfCommandId(kSavedTabGroupsMenuPlaceholder)) {
    RemoveItemAt(*index);
  }

  // Remove upstream's dev tools menu and associated separator.
  // It'll be changed its position in more tools.
  if (const auto index = more_tools_model->GetIndexOfCommandId(IDC_DEV_TOOLS)) {
    // If task manager is not existed, just remove separator above the dev tools
    // item. Otherwise, remove separator and item both.
    DCHECK_EQ(ui::MenuModel::TYPE_SEPARATOR,
              more_tools_model->GetTypeAt((*index) - 1));
    if (!more_tools_model->GetIndexOfCommandId(IDC_TASK_MANAGER_APP_MENU)
             .has_value()) {
      more_tools_model->RemoveItemAt((*index) - 1);
    } else {
      more_tools_model->RemoveItemAt(*index);
      more_tools_model->RemoveItemAt((*index) - 1);
    }
  }

#if BUILDFLAG(ENABLE_SPEEDREADER)
  if (base::FeatureList::IsEnabled(
          speedreader::features::kSpeedreaderFeature)) {
    // Remove upstream's `Reading Mode` item as we have our own `Speed reader`.
    // Also remove associated separator.
    if (const auto index =
            more_tools_model->GetIndexOfCommandId(IDC_SHOW_READING_MODE)) {
      CHECK_EQ(ui::MenuModel::TYPE_SEPARATOR,
               more_tools_model->GetTypeAt(*index + 1));
      more_tools_model->RemoveItemAt(*index + 1);
      more_tools_model->RemoveItemAt(*index);
    }
  }
#endif  // BUILDFLAG(ENABLE_SPEEDREADER)

  // Remove upstream's "Customize Chrome" menu item, as we plan to enhance this
  // feature before exposing it to users
  if (const auto index = more_tools_model->GetIndexOfCommandId(
          IDC_SHOW_CUSTOMIZE_CHROME_SIDE_PANEL)) {
    more_tools_model->RemoveItemAt(*index);
  }

  // Remove upstream's about menu. It's moved into help sub menu.
  if (const auto index = GetIndexOfCommandId(IDC_ABOUT)) {
    RemoveItemAt(*index);
  }

  // Remove upstream's Chrome Enterprise release notes link shown for managed
  // browsers on Linux, as it's not relevant to Crux.
  if (const auto index =
          GetIndexOfCommandId(IDC_CHROME_ENTERPRISE_RELEASE_NOTES)) {
    RemoveItemAt(*index);
  }

  // Remove upstream's Screenshot menu from Save and share menu. We'll move it
  // to appear after "Save Page As..." menu item.
  ui::SimpleMenuModel* save_and_share_model =
      static_cast<ui::SimpleMenuModel*>(GetSubmenuModelAt(
          GetIndexOfCommandId(kSaveAndShareMenuPlaceholder).value()));
  CHECK(save_and_share_model);

  // Find the Screenshot menu item in the Save and Share submenu.
  if (auto screenshot_index = save_and_share_model->GetIndexOfCommandId(
          IDC_SHARING_HUB_SCREENSHOT)) {
    save_and_share_model->RemoveItemAt(*screenshot_index);
  }
}

void CruxAppMenuModel::ExecuteCommand(int id, int event_flags) {
  if (id == IDC_MANAGE_CHROME_PROFILES) {
    chrome::ShowSettingsSubPage(browser(), "profiles");
    return;
  }
  if (id == IDC_SHOW_CRUX_MOUSE_SETTINGS) {
    chrome::ShowSettingsSubPage(browser(), "cruxMouse");
    return;
  }
  if (id == IDC_EDIT_PERSONAL_DETAILS || id == IDC_FILL_PERSONAL_DETAILS) {
    crux::ShowPersonalDetails(browser(), id == IDC_FILL_PERSONAL_DETAILS);
    return;
  }
  if (id == IDC_NEW_INCOGNITO_WINDOW) {
    if (!IsCommandIdEnabled(id)) {
      return;
    }
    auto* profile = browser()->GetProfile()->GetOriginalProfile();
    auto* private_profile =
        profile->GetPrimaryOTRProfile(/*create_if_needed=*/true);
    if (auto* window = ProfileBrowserCollection::GetForProfile(private_profile)
                           ->FindTabbedBrowser()) {
      chrome::NewTab(window, NewTabTypes::kNewTabCommand);
      BrowserWindow::FromBrowser(window)->Show();
    } else {
      chrome::NewIncognitoWindow(profile);
    }
    return;
  }
#if defined(TOOLKIT_VIEWS)
  if (id == IDC_SIDEBAR_SHOW_OPTION_ALWAYS ||
      id == IDC_SIDEBAR_SHOW_OPTION_MOUSEOVER ||
      id == IDC_SIDEBAR_SHOW_OPTION_NEVER) {
    auto* service =
        sidebar::SidebarServiceFactory::GetForProfile(browser()->GetProfile());
    service->SetSidebarShowOption(ConvertIDCToSidebarShowOptions(id));
    return;
  }
#endif  // defined(TOOLKIT_VIEWS)

  return AppMenuModel::ExecuteCommand(id, event_flags);
}

bool CruxAppMenuModel::IsCommandIdEnabled(int id) const {
  if (id == IDC_SHOW_CRUX_MOUSE_SETTINGS) {
    return true;
  }
  if (id == IDC_EDIT_PERSONAL_DETAILS || id == IDC_FILL_PERSONAL_DETAILS) {
    return !browser()->GetProfile()->IsOffTheRecord();
  }
#if defined(TOOLKIT_VIEWS)
  if (id == IDC_SIDEBAR_SHOW_OPTION_ALWAYS ||
      id == IDC_SIDEBAR_SHOW_OPTION_MOUSEOVER ||
      id == IDC_SIDEBAR_SHOW_OPTION_NEVER) {
    return sidebar::CanUseSidebar(browser());
  }
#endif  // defined(TOOLKIT_VIEWS)

  return AppMenuModel::IsCommandIdEnabled(id);
}

size_t CruxAppMenuModel::GetNextIndexOfCruxProductsSection() const {
  std::vector<int> commands_to_check = {IDC_SHOW_CRUX_VPN_PANEL,
                                        IDC_CRUX_VPN_MENU,
                                        IDC_SHOW_CRUX_WALLET,
                                        IDC_TOGGLE_AI_CHAT,
                                        IDC_NEW_OFFTHERECORD_WINDOW_TOR,
                                        IDC_NEW_INCOGNITO_WINDOW,
                                        IDC_NEW_WINDOW};
  const auto last_index_of_second_section =
      GetProperItemIndex(commands_to_check, false).value();
  const auto last_cmd_id_of_second_section =
      GetCommandIdAt(last_index_of_second_section);

  // If |last_cmd_id_of_second_section| is from new tab & windows section,
  // no item is added to second section yet.
  if (last_cmd_id_of_second_section == IDC_NEW_OFFTHERECORD_WINDOW_TOR ||
      last_cmd_id_of_second_section == IDC_NEW_INCOGNITO_WINDOW ||
      last_cmd_id_of_second_section == IDC_NEW_WINDOW) {
    // Used additional "+1" to skip separator.
    DCHECK_EQ(ui::MenuModel::TYPE_SEPARATOR,
              GetTypeAt(last_index_of_second_section + 1));
    return last_index_of_second_section + 2;
  }

  return last_index_of_second_section + 1;
}

std::optional<size_t> CruxAppMenuModel::GetProperItemIndex(
    std::vector<int> commands_to_check,
    bool insert_next) const {
  const size_t commands_size = commands_to_check.size();
  for (size_t i = 0; i < commands_size; i++) {
    std::optional<size_t> item_index =
        GetIndexOfCommandId(commands_to_check[i]);
    if (item_index.has_value()) {
      return insert_next ? item_index.value() + 1 : item_index;
    }
  }

  NOTREACHED() << "At least, a menu item for this command should exist: "
               << commands_to_check[commands_size - 1];
}

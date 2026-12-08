/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/tabs/crux_tab_layout_menu.h"

#include <memory>
#include <optional>

#include "base/functional/bind.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "base/task/sequenced_task_runner.h"
#include "base/time/time.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/views/frame/browser_view.h"
#include "crux/browser/ui/crux_mouse/crux_mouse_suspend.h"
#include "crux/browser/ui/tabs/crux_tab_mode.h"
#include "crux/grit/crux_generated_resources.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/mojom/menu_source_type.mojom.h"
#include "ui/menus/simple_menu_model.h"
#include "ui/views/controls/menu/menu_controller.h"
#include "ui/views/controls/menu/menu_item_view.h"
#include "ui/views/controls/menu/menu_model_adapter.h"
#include "ui/views/controls/menu/menu_runner.h"

namespace crux_tabs {

namespace {

// In the order the menu lists them.
constexpr struct {
  CruxTabMode mode;
  int label;
} kLayouts[] = {
    {CruxTabMode::kClassic,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_CLASSIC},
    {CruxTabMode::kCruxHorizontal,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_HORIZONTAL},
    {CruxTabMode::kClassicVertical,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_CLASSIC_VERTICAL},
    {CruxTabMode::kCruxVertical,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_VERTICAL},
    {CruxTabMode::kSafari,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_SAFARI},
    {CruxTabMode::kCruxSafari,
     IDS_SETTINGS_APPEARANCE_SETTINGS_CRUX_TAB_MODE_CRUX_SAFARI},
};

// Command ids are offset by one: views menus treat 0 as the root item.
int CommandIdFor(CruxTabMode mode) {
  return static_cast<int>(mode) + 1;
}

bool g_menu_showing = false;

// Owns itself from Show() until the menu closes.
class TabLayoutMenu : public ui::SimpleMenuModel::Delegate {
 public:
  explicit TabLayoutMenu(Profile* profile) : profile_(profile) {
    for (const auto& layout : kLayouts) {
      model_.AddRadioItemWithStringId(CommandIdFor(layout.mode), layout.label,
                                      /*group_id=*/0);
    }
  }
  TabLayoutMenu(const TabLayoutMenu&) = delete;
  TabLayoutMenu& operator=(const TabLayoutMenu&) = delete;
  ~TabLayoutMenu() override { g_menu_showing = false; }

  void Show(views::Widget* parent, const gfx::Rect& anchor) {
    auto root = adapter_.CreateMenu();
    views::MenuItemView* const root_item = root.get();
    runner_ = std::make_unique<views::MenuRunner>(
        std::move(root), views::MenuRunner::HAS_MNEMONICS);
    g_menu_showing = true;
    // Arrows move through the menu even while Ctrl is still held.
    crux_mouse_suspend_.emplace();
    runner_->RunMenuAt(parent, nullptr, anchor,
                       views::MenuAnchorPosition::kTopLeft,
                       ui::mojom::MenuSourceType::kKeyboard);
    // Start on the current layout, so one arrow press reaches a neighbour.
    // On Wayland the menu shows asynchronously and the pointer entering it
    // can clear the selection, so try a few times while nothing is selected.
    root_item_ = root_item;
    for (const int delay_ms : {0, 100, 250}) {
      base::SequencedTaskRunner::GetCurrentDefault()->PostDelayedTask(
          FROM_HERE,
          base::BindOnce(&TabLayoutMenu::SelectCurrentLayout,
                         weak_factory_.GetWeakPtr()),
          base::Milliseconds(delay_ms));
    }
  }

 private:
  // ui::SimpleMenuModel::Delegate:
  bool IsCommandIdChecked(int command_id) const override {
    return command_id ==
           CommandIdFor(GetEffectiveCruxTabMode(*profile_->GetPrefs()));
  }
  void ExecuteCommand(int command_id, int event_flags) override {
    SetCruxTabMode(*profile_->GetPrefs(), g_browser_process->local_state(),
                   static_cast<CruxTabMode>(command_id - 1));
  }

  void SelectCurrentLayout() {
    auto* controller = views::MenuController::GetActiveInstance();
    if (!controller || !g_menu_showing) {
      return;
    }
    // Leave a choice the user already made with the arrows. Opening from the
    // keyboard may itself have selected the first item.
    const views::MenuItemView* first = root_item_->GetMenuItemByID(
        CommandIdFor(kLayouts[0].mode));
    if (auto* selected = controller->GetSelectedMenuItem();
        selected && selected != root_item_ && selected != first) {
      return;
    }
    if (auto* item = root_item_->GetMenuItemByID(
            CommandIdFor(GetEffectiveCruxTabMode(*profile_->GetPrefs())))) {
      controller->SelectItemAndOpenSubmenu(item);
    }
  }

  void OnMenuClosed() {
    g_menu_showing = false;
    crux_mouse_suspend_.reset();
    // The runner is still unwinding; delete afterwards.
    base::SequencedTaskRunner::GetCurrentDefault()->DeleteSoon(FROM_HERE, this);
  }

  raw_ptr<Profile> profile_;
  ui::SimpleMenuModel model_{this};
  views::MenuModelAdapter adapter_{
      &model_, base::BindRepeating(&TabLayoutMenu::OnMenuClosed,
                                   base::Unretained(this))};
  std::unique_ptr<views::MenuRunner> runner_;
  std::optional<crux_mouse::ScopedSuspend> crux_mouse_suspend_;
  raw_ptr<views::MenuItemView> root_item_ = nullptr;
  base::WeakPtrFactory<TabLayoutMenu> weak_factory_{this};
};

}  // namespace

void ShowTabLayoutMenu(BrowserWindowInterface* browser) {
  auto* browser_view = BrowserView::GetBrowserViewForBrowser(browser);
  if (!browser_view || !browser_view->GetWidget() || g_menu_showing) {
    return;
  }
  views::View* contents = browser_view->contents_container();
  gfx::Rect anchor =
      contents ? contents->GetLocalBounds() : browser_view->GetLocalBounds();
  anchor = gfx::Rect(anchor.x() + 16, anchor.y() + 16, 0, 0);
  views::View::ConvertRectToScreen(contents ? contents : browser_view, &anchor);
  (new TabLayoutMenu(browser->GetProfile()))
      ->Show(browser_view->GetWidget(), anchor);
}

}  // namespace crux_tabs

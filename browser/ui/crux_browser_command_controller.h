/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_BROWSER_COMMAND_CONTROLLER_H_
#define CRUX_BROWSER_UI_CRUX_BROWSER_COMMAND_CONTROLLER_H_

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "crux/components/crux_vpn/common/buildflags/buildflags.h"
#include "crux/components/crux_wallet/common/buildflags/buildflags.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "build/build_config.h"
#include "chrome/browser/ui/browser_command_controller.h"
#include "chrome/browser/ui/tabs/tab_strip_model_observer.h"
#include "components/prefs/pref_change_registrar.h"
#include "ui/base/mojom/window_open_disposition.mojom-forward.h"

#if BUILDFLAG(ENABLE_CRUX_VPN)
#include "crux/components/crux_vpn/browser/crux_vpn_service_observer.h"
#endif

class CruxAppMenuBrowserTest;
class CruxAppMenuModelBrowserTest;
class CruxBrowserCommandControllerTest;
class BrowserWindowInterface;
enum class TabChangeType;

namespace content {
class WebContents;
}

// This namespace is needed for a chromium_src override
namespace chrome {

class CruxBrowserCommandController : public chrome::BrowserCommandController
#if BUILDFLAG(ENABLE_CRUX_VPN)
    ,
                                      public crux_vpn::CruxVpnServiceObserver
#endif
{
 public:
  explicit CruxBrowserCommandController(BrowserWindowInterface* bwi);
  CruxBrowserCommandController(const CruxBrowserCommandController&) = delete;
  CruxBrowserCommandController& operator=(
      const CruxBrowserCommandController&) = delete;
  ~CruxBrowserCommandController() override;

#if BUILDFLAG(ENABLE_TOR)
  void UpdateCommandForTor();
#endif

 protected:
  void OnTabChangedAt(tabs::TabInterface* tab,
                      TabChangeType change_type) override;
  void OnTabPinnedStateChanged(tabs::TabInterface* tab, int index) override;
  void OnTabStripModelChanged(
      TabStripModel* tab_strip_model,
      const TabStripModelChange& change,
      const TabStripSelectionChange& selection) override;
  void OnTabGroupChanged(const TabGroupChange& change) override;
  void OnSplitTabChanged(const SplitTabChange& change) override;
  void UpdateCommandsForFullscreenMode() override;

 private:
  friend class ::CruxAppMenuBrowserTest;
  friend class ::CruxAppMenuModelBrowserTest;
  friend class ::CruxBrowserCommandControllerTest;

  // Overriden from CommandUpdater:
  bool SupportsCommand(int id) const override;
  bool IsCommandEnabled(int id) const override;
  bool ExecuteCommandWithDispositionAndContext(
      int id,
      ui::mojom::WindowOpenDisposition disposition,
      std::optional<actions::ActionInvocationContext> context,
      base::TimeTicks time_stamp) override;
  void AddCommandObserver(int id, CommandObserver* observer) override;
  void RemoveCommandObserver(int id, CommandObserver* observer) override;
  void RemoveCommandObserver(CommandObserver* observer) override;
  bool UpdateCommandEnabled(int id, bool state) override;

#if BUILDFLAG(ENABLE_CRUX_VPN)
  // crux_vpn::CruxVpnServiceObserver overrides:
  void OnPurchasedStateChanged(
      crux_vpn::mojom::PurchasedState state,
      const std::optional<std::string>& description) override;
#endif

  void InitCruxCommandState();
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  void UpdateCommandForCruxRewards();
#endif
  void UpdateCommandForWebcompatReporter();
  void UpdateCommandForCruxSync();
#if BUILDFLAG(ENABLE_CRUX_WALLET)
  void UpdateCommandForCruxWallet();
#endif
  void UpdateCommandForSidebar();
  void UpdateCommandForAIChat();
  void UpdateCommandForCruxVPN();
  void UpdateCommandForPlaylist();
  void UpdateCommandForWaybackMachine();
  void UpdateCommandsForTabs();
  void UpdateCommandsForSend();
  // Enables IDC_BLOCK_ELEMENTS only when the active tab is an http(s) page,
  // where the element picker can run.
  void UpdateCommandForBlockElements();
  void UpdateCommandsForPin();
  void UpdateCommandForFocusMode();
  void UpdateCommandForSplitView();

  bool ExecuteCruxCommandWithDisposition(
      int id,
      ui::mojom::WindowOpenDisposition disposition,
      base::TimeTicks time_stamp);

  // Switches the tab strip mode and updates the layout for it.
  void ToggleVerticalTabStrip();
#if BUILDFLAG(IS_MAC)
  void ToggleVerticalTabsWhileFullscreen();
  void ApplyPendingVerticalTabsToggle();
#endif

  PrefChangeRegistrar pref_change_registrar_;
  const raw_ref<BrowserWindowInterface> browser_;

  CommandUpdaterImpl crux_command_updater_;

#if BUILDFLAG(IS_MAC)
  // The vertical tabs mode requested while the window was fullscreen, applied
  // when it leaves fullscreen. Unset when there's nothing to apply.
  std::optional<bool> pending_vertical_tabs_enabled_;

  base::WeakPtrFactory<CruxBrowserCommandController> weak_factory_{this};
#endif
};

}  // namespace chrome

#endif  // CRUX_BROWSER_UI_CRUX_BROWSER_COMMAND_CONTROLLER_H_

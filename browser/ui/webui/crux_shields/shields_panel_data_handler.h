// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_WEBUI_CRUX_SHIELDS_SHIELDS_PANEL_DATA_HANDLER_H_
#define CRUX_BROWSER_UI_WEBUI_CRUX_SHIELDS_SHIELDS_PANEL_DATA_HANDLER_H_

#include <string>
#include <vector>

#include "base/memory/raw_ptr.h"
#include "base/memory/raw_ref.h"
#include "base/memory/weak_ptr.h"
#include "base/task/cancelable_task_tracker.h"
#include "crux/browser/crux_shields/crux_shields_tab_helper.h"
#include "crux/components/crux_shields/core/common/crux_shields_panel.mojom.h"
#include "crux/components/crux_shields/core/common/shields_settings.mojom.h"
#include "chrome/browser/ui/tabs/tab_strip_model_observer.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/receiver.h"
#include "mojo/public/cpp/bindings/remote.h"

class TabStripModel;
class TopChromeWebUIController;

namespace favicon {
class FaviconService;
}  // namespace favicon

namespace crux_shields {
class CruxShieldsSettingsService;
}  // namespace crux_shields

class ShieldsPanelDataHandler
    : public crux_shields::mojom::DataHandler,
      public crux_shields::CruxShieldsTabHelper::Observer,
      public TabStripModelObserver {
 public:
  ShieldsPanelDataHandler(
      mojo::PendingReceiver<crux_shields::mojom::DataHandler>
          data_handler_receiver,
      TopChromeWebUIController* webui_controller,
      TabStripModel* tab_strip_model,
      favicon::FaviconService* favicon_service,
      crux_shields::CruxShieldsSettingsService& crux_shields_settings);

  ShieldsPanelDataHandler(const ShieldsPanelDataHandler&) = delete;
  ShieldsPanelDataHandler& operator=(const ShieldsPanelDataHandler&) = delete;
  ~ShieldsPanelDataHandler() override;

  // mojom::DataHandler
  void RegisterUIHandler(mojo::PendingRemote<crux_shields::mojom::UIHandler>
                             ui_handler_receiver) override;
  void GetSiteBlockInfo(GetSiteBlockInfoCallback callback) override;
  void GetSiteSettings(GetSiteSettingsCallback callback) override;
  void SetAdBlockMode(crux_shields::mojom::AdBlockMode callback) override;
  void SetFingerprintMode(crux_shields::mojom::FingerprintMode mode) override;
  void SetCookieBlockMode(crux_shields::mojom::CookieBlockMode mode) override;
  void SetHttpsUpgradeMode(
      crux_shields::mojom::HttpsUpgradeMode mode) override;
  void SetIsNoScriptsEnabled(bool is_enabled) override;
  void SetCruxShieldsEnabled(bool is_enabled) override;
  void SetCruxShieldsAdBlockOnlyModeEnabled(bool is_enabled) override;
  void SetCruxShieldsAdBlockOnlyModePromptDismissed() override;
  void SetForgetFirstPartyStorageEnabled(bool is_enabled) override;
  void OpenWebCompatWindow() override;
  void UpdateFavicon() override;
  void AllowScriptsOnce(const std::vector<std::string>& origins) override;
  void BlockAllowedScripts(const std::vector<std::string>& origins) override;
  void SetWebcompatEnabled(ContentSettingsType webcompat_settings_type,
                           bool enabled) override;
  void ResetBlockedElements() override;
  void AreAnyBlockedElementsPresent(
      AreAnyBlockedElementsPresentCallback callback) override;
  void IsResourceFaviconAvailable(
      const GURL& url,
      IsResourceFaviconAvailableCallback callback) override;

 private:
  void UpdateSiteBlockInfo();

  // CruxShieldsTabHelper::Observer
  void OnResourcesChanged() override;
  void OnFaviconUpdated() override;
  void OnShieldsAdBlockOnlyModeEnabledChanged() override;

  // TabStripModelObserver
  void OnTabStripModelChanged(
      TabStripModel* tab_strip_model,
      const TabStripModelChange& change,
      const TabStripSelectionChange& selection) override;

  mojo::Receiver<crux_shields::mojom::DataHandler> data_handler_receiver_;
  mojo::Remote<crux_shields::mojom::UIHandler> ui_handler_remote_;
  crux_shields::mojom::SiteBlockInfo site_block_info_;
  base::CancelableTaskTracker cancelable_task_tracker_;
  raw_ptr<TopChromeWebUIController> const webui_controller_;  // not owned
  // Invalidated when the tab closes, before the tab strip notifies this.
  base::WeakPtr<crux_shields::CruxShieldsTabHelper>
      active_shields_data_controller_;

  raw_ptr<favicon::FaviconService> favicon_service_;  // not owned
  const raw_ref<crux_shields::CruxShieldsSettingsService>
      crux_shields_settings_;  // not owned
};

#endif  // CRUX_BROWSER_UI_WEBUI_CRUX_SHIELDS_SHIELDS_PANEL_DATA_HANDLER_H_

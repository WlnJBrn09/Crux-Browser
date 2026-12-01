// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_REWARDS_ACTION_VIEW_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_REWARDS_ACTION_VIEW_H_

#include <memory>
#include <string>
#include <utility>

#include "base/memory/raw_ptr.h"
#include "base/memory/weak_ptr.h"
#include "crux/browser/crux_rewards/rewards_tab_helper.h"
#include "crux/browser/ui/crux_rewards/rewards_panel_coordinator.h"
#include "crux/components/crux_rewards/content/rewards_notification_service.h"
#include "crux/components/crux_rewards/content/rewards_notification_service_observer.h"
#include "crux/components/crux_rewards/content/rewards_service.h"
#include "crux/components/crux_rewards/content/rewards_service_observer.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "chrome/browser/ui/tabs/tab_strip_model_observer.h"
#include "chrome/browser/ui/views/toolbar/toolbar_button.h"
#include "components/prefs/pref_change_registrar.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/color/color_variant.h"
#include "ui/gfx/geometry/skia_conversions.h"
#include "ui/views/widget/widget_observer.h"

static_assert(BUILDFLAG(ENABLE_CRUX_REWARDS));

class Profile;
class TabStripModel;
class WebUIBubbleManager;

namespace tabs {
class TabInterface;
}  // namespace tabs

// A button that lives in the actions container and opens the Rewards panel. The
// button has an associated context menu and can be hidden by user settings.
class CruxRewardsActionView
    : public ToolbarButton,
      public views::WidgetObserver,
      public TabStripModelObserver,
      public crux_rewards::RewardsTabHelper::Observer,
      public crux_rewards::RewardsPanelCoordinator::Observer,
      public crux_rewards::RewardsServiceObserver,
      public crux_rewards::RewardsNotificationServiceObserver {
  METADATA_HEADER(CruxRewardsActionView, ToolbarButton)
 public:
  explicit CruxRewardsActionView(
      BrowserWindowInterface* browser_window_interface);

  ~CruxRewardsActionView() override;

  CruxRewardsActionView(const CruxRewardsActionView&) = delete;
  CruxRewardsActionView& operator=(const CruxRewardsActionView&) = delete;

  void Update();

  void ClosePanelForTesting();

  const std::string& GetPublisherIdForTesting() const {
    return publisher_registered_.first;
  }

  // views::View:
  gfx::Rect GetAnchorBoundsInScreen() const override;

  // views::LabelButton:
  std::unique_ptr<views::LabelButtonBorder> CreateDefaultBorder()
      const override;
  void OnThemeChanged() override;

  // views::WidgetObserver:
  void OnWidgetDestroying(views::Widget* widget) override;

  // TabStripModelObserver:
  void OnTabStripModelChanged(
      TabStripModel* tab_strip_model,
      const TabStripModelChange& change,
      const TabStripSelectionChange& selection) override;

  // crux_rewards::RewardsTabHelper::Observer:
  void OnPublisherForTabUpdated(const std::string& publisher_id) override;

  // crux_rewards::RewardsPanelCoordinator::Observer:
  void OnRewardsPanelRequested() override;

  // crux_rewards::RewardsServiceObserver:
  void OnPublisherRegistryUpdated() override;

  void OnPublisherUpdated(const std::string& publisher_id) override;

  // crux_rewards::RewardsNotificationServiceObserver:
  void OnNotificationAdded(
      crux_rewards::RewardsNotificationService* service,
      const crux_rewards::RewardsNotificationService::RewardsNotification&
          notification) override;

  void OnNotificationDeleted(
      crux_rewards::RewardsNotificationService* service,
      const crux_rewards::RewardsNotificationService::RewardsNotification&
          notification) override;

 private:
  void OnButtonPressed();
  void OnPreferencesChanged(const std::string& key);
  content::WebContents* GetActiveWebContents();
  crux_rewards::RewardsService* GetRewardsService();
  crux_rewards::RewardsNotificationService* GetNotificationService();
  bool IsPanelOpen();
  void ToggleRewardsPanel();
  gfx::ImageSkia GetRewardsIcon();
  std::pair<std::string, ui::ColorVariant> GetBadgeTextAndBackground();
  size_t GetRewardsNotificationCount();
  bool UpdatePublisherStatus();
  void IsPublisherRegisteredCallback(const std::string& publisher_id,
                                     bool is_registered);
  void UpdateTabHelper(tabs::TabInterface* old_tab,
                       tabs::TabInterface* new_tab);

  using WidgetObservation =
      base::ScopedObservation<views::Widget, views::WidgetObserver>;

  using RewardsObservation =
      base::ScopedObservation<crux_rewards::RewardsService,
                              crux_rewards::RewardsServiceObserver>;

  using NotificationServiceObservation = base::ScopedObservation<
      crux_rewards::RewardsNotificationService,
      crux_rewards::RewardsNotificationServiceObserver>;

  raw_ptr<BrowserWindowInterface> browser_window_interface_ = nullptr;
  raw_ptr<crux_rewards::RewardsPanelCoordinator> panel_coordinator_ = nullptr;
  std::unique_ptr<WebUIBubbleManager> bubble_manager_;
  PrefChangeRegistrar pref_change_registrar_;
  std::pair<std::string, bool> publisher_registered_;
  crux_rewards::RewardsPanelCoordinator::Observation panel_observation_{this};
  WidgetObservation bubble_observation_{this};
  RewardsObservation rewards_service_observation_{this};
  NotificationServiceObservation notification_service_observation_{this};
  base::WeakPtrFactory<CruxRewardsActionView> weak_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_REWARDS_ACTION_VIEW_H_

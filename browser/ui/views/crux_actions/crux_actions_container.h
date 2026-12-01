/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_ACTIONS_CONTAINER_H_
#define CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_ACTIONS_CONTAINER_H_

#include "base/gtest_prod_util.h"
#include "base/memory/raw_ptr.h"
#include "crux/components/crux_rewards/core/buildflags/buildflags.h"
#include "components/prefs/pref_member.h"
#include "ui/base/metadata/metadata_header_macros.h"
#include "ui/gfx/skia_util.h"
#include "ui/views/view.h"

class CruxActionViewController;
class CruxActionsContainerTest;
class CruxShieldsActionView;
class BrowserWindowInterface;
class Profile;

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
class CruxRewardsActionView;
class RewardsBrowserTest;
#endif

#if BUILDFLAG(ENABLE_CRUX_REWARDS)
namespace policy {
FORWARD_DECLARE_TEST(CruxRewardsPolicyTest, RewardsIconIsHidden);
}
#endif

namespace views {
class Button;
}

// This View contains all the built-in CruxActions such as Shields and Payments
// TODO(petemill): consider splitting to separate model, like
// ToolbarActionsModel and ToolbarActionsBar
class CruxActionsContainer : public views::View {
  METADATA_HEADER(CruxActionsContainer, views::View)

 public:
  CruxActionsContainer(BrowserWindowInterface* browser_window_interface,
                        Profile* profile);
  CruxActionsContainer(const CruxActionsContainer&) = delete;

  CruxActionsContainer& operator=(const CruxActionsContainer&) = delete;

  ~CruxActionsContainer() override;

  void Init();
  void Update();
  void SetShouldHide(bool should_hide);

  // views::View:
  void ChildPreferredSizeChanged(views::View* child) override;

 private:
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  FRIEND_TEST_ALL_PREFIXES(policy::CruxRewardsPolicyTest, RewardsIconIsHidden);
  friend class ::CruxActionsContainerTest;
  friend class ::RewardsBrowserTest;

  bool ShouldShowCruxRewardsAction() const;
  void AddActionViewForRewards();
  // Crux Rewards preferences change observers callback.
  void OnCruxRewardsPreferencesChanged();
#endif
  void AddActionViewForShields();

  void UpdateVisibility();
  gfx::Size GetActionSize() const;

  bool should_hide_ = false;

  // The Browser this LocationBarView is in.  Note that at least
  // chromeos::SimpleWebViewDialog uses a LocationBarView outside any browser
  // window, so this may be NULL.
  raw_ptr<BrowserWindowInterface> browser_window_interface_ = nullptr;

  raw_ptr<CruxShieldsActionView> shields_action_btn_ = nullptr;
#if BUILDFLAG(ENABLE_CRUX_REWARDS)
  raw_ptr<CruxRewardsActionView> rewards_action_btn_ = nullptr;

  // Listen for Crux Rewards preferences changes.
  BooleanPrefMember show_crux_rewards_button_;
  BooleanPrefMember rewards_disabled_by_policy_;
#endif

  base::WeakPtrFactory<CruxActionsContainer> weak_ptr_factory_{this};
};

#endif  // CRUX_BROWSER_UI_VIEWS_CRUX_ACTIONS_CRUX_ACTIONS_CONTAINER_H_

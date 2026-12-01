/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/toolbar/crux_vpn_menu_model.h"

#include "base/feature_list.h"
#include "crux/app/crux_command_ids.h"
#include "crux/components/crux_vpn/common/crux_vpn_utils.h"
#include "crux/components/crux_vpn/common/features.h"
#include "crux/components/crux_vpn/common/pref_names.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/ui/browser_commands.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "components/prefs/pref_service.h"

#if BUILDFLAG(IS_WIN)
#include "crux/browser/crux_vpn/win/storage_utils.h"
#endif

CruxVPNMenuModel::CruxVPNMenuModel(BrowserWindowInterface* browser,
                                     PrefService* profile_prefs)
    : SimpleMenuModel(this), profile_prefs_(profile_prefs), browser_(browser) {
  Build();
}

CruxVPNMenuModel::~CruxVPNMenuModel() = default;

void CruxVPNMenuModel::Build() {
  AddItemWithStringId(IDC_TOGGLE_CRUX_VPN, IDS_CRUX_VPN_MENU);
  AddSeparator(ui::NORMAL_SEPARATOR);
  if (!IsCruxVPNButtonVisible()) {
    AddItemWithStringId(IDC_TOGGLE_CRUX_VPN_TOOLBAR_BUTTON,
                        IDS_CRUX_VPN_SHOW_VPN_BUTTON_MENU_ITEM);
  }
#if BUILDFLAG(IS_WIN)
  if (!IsTrayIconEnabled()) {
    AddItemWithStringId(IDC_TOGGLE_CRUX_VPN_TRAY_ICON,
                        IDS_CRUX_VPN_SHOW_VPN_TRAY_ICON_MENU_ITEM);
  }
#endif  // BUILDFLAG(IS_WIN)
  AddItemWithStringId(IDC_SEND_CRUX_VPN_FEEDBACK,
                      IDS_CRUX_VPN_SHOW_FEEDBACK_MENU_ITEM);
  AddItemWithStringId(IDC_ABOUT_CRUX_VPN, IDS_CRUX_VPN_ABOUT_VPN_MENU_ITEM);
  AddItemWithStringId(IDC_MANAGE_CRUX_VPN_PLAN,
                      IDS_CRUX_VPN_MANAGE_MY_PLAN_MENU_ITEM);
}

void CruxVPNMenuModel::ExecuteCommand(int command_id, int event_flags) {
  chrome::ExecuteCommand(browser_, command_id);
}

bool CruxVPNMenuModel::IsCruxVPNButtonVisible() const {
  return profile_prefs_->GetBoolean(crux_vpn::prefs::kCruxVPNShowButton);
}

#if BUILDFLAG(IS_WIN)
bool CruxVPNMenuModel::IsTrayIconEnabled() const {
  if (tray_icon_enabled_for_testing_.has_value()) {
    return tray_icon_enabled_for_testing_.value();
  }

  return crux_vpn::IsVPNTrayIconEnabled();
}
#endif

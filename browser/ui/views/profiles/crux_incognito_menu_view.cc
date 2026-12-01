/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/profiles/crux_incognito_menu_view.h"

#include <memory>
#include <optional>
#include <utility>

#include "base/check.h"
#include "crux/app/vector_icons/vector_icons.h"
#include "crux/components/tor/buildflags/buildflags.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "crux/grit/crux_generated_resources.h"
#include "chrome/app/vector_icons/vector_icons.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/profiles/profile_manager.h"
#include "chrome/browser/profiles/profile_window.h"
#include "chrome/browser/ui/views/chrome_layout_provider.h"
#include "chrome/grit/generated_resources.h"
#include "components/vector_icons/vector_icons.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/models/image_model.h"

#if BUILDFLAG(ENABLE_TOR)
#include "crux/browser/tor/tor_profile_manager.h"
#include "crux/browser/tor/tor_profile_service_factory.h"
#endif

namespace {

#if BUILDFLAG(ENABLE_TOR)
bool ShouldShowTorProfileButton(Profile* profile) {
  DCHECK(profile);
  return !TorProfileServiceFactory::IsTorDisabled(profile) && !profile->IsTor();
}
#endif

int GetProfileMenuTitleId(Profile& profile) {
  return profile.IsTor() ? IDS_TOR_PROFILE_NAME : IDS_PRIVATE_PROFILE_NAME;
}

int GetProfileMenuCloseButtonTextId(Profile& profile) {
  return profile.IsTor() ? IDS_PROFILES_EXIT_TOR : IDS_PROFILES_EXIT_PRIVATE;
}

}  // namespace

void CruxIncognitoMenuView::BuildMenu() {
#if BUILDFLAG(ENABLE_TOR)
  AddTorButton();
#endif

  AddFeatureButton(
      l10n_util::GetStringUTF16(GetProfileMenuCloseButtonTextId(profile())),
      base::BindRepeating(&CruxIncognitoMenuView::OnExitButtonClicked,
                          base::Unretained(this)),
      kLeoCloseIcon);
}

void CruxIncognitoMenuView::AddedToWidget() {
  IncognitoMenuView::AddedToWidget();

  ChromeLayoutProvider* provider = ChromeLayoutProvider::Get();
  // The icon color is set to match the menu text, which guarantees sufficient
  // contrast and a consistent visual appearance.
  const ui::ColorId icon_color = provider->GetTypographyProvider().GetColorId(
      views::style::CONTEXT_LABEL, views::style::STYLE_PRIMARY);

  IdentitySectionParams params;
  params.title = l10n_util::GetStringUTF16(GetProfileMenuTitleId(profile()));
  params.profile_image_padding = std::nearbyint(kIdentityInfoImageSize * 0.25f);
  params.profile_image =
      ui::ImageModel::FromVectorIcon(kIncognitoProfileIcon, icon_color);
  SetProfileIdentityWithCallToAction(std::move(params));
  AddBottomMargin();
}

#if BUILDFLAG(ENABLE_TOR)
void CruxIncognitoMenuView::AddTorButton() {
  if (ShouldShowTorProfileButton(&profile())) {
    AddFeatureButton(
        l10n_util::GetStringUTF16(IDS_PROFILES_OPEN_TOR_PROFILE_BUTTON),
        base::BindRepeating(&CruxIncognitoMenuView::OnTorProfileButtonClicked,
                            base::Unretained(this)),
        vector_icons::kLaunchOldIcon);
  }
}

void CruxIncognitoMenuView::OnTorProfileButtonClicked() {
  TorProfileManager::SwitchToTorProfile(&profile());
}
#endif

std::u16string CruxIncognitoMenuView::GetAccessibleWindowTitle() const {
  return profile().IsTor() ? l10n_util::GetStringUTF16(IDS_TOR_PROFILE_NAME)
                           : IncognitoMenuView::GetAccessibleWindowTitle();
}

void CruxIncognitoMenuView::OnExitButtonClicked() {
  if (profile().IsTor()) {
    OnActionableItemClicked(ActionableItem::kExitProfileButton);
#if BUILDFLAG(ENABLE_TOR)
    TorProfileManager::CloseTorProfileWindows(&profile());
#endif
  } else {
    IncognitoMenuView::OnExitButtonClicked();
  }
}

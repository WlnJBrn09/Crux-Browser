// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/browser/ui/views/profiles/avatar_toolbar_button_state_manager.h"

#include "crux/components/vector_icons/vector_icons.h"
#include "chrome/browser/profiles/profile.h"

namespace profiles {
// Defined in //crux/browser/profiles:chromium_impl.
const gfx::VectorIcon& GetCruxGuestAvatarIcon();
}  // namespace profiles

namespace {

// Creates a Crux-specific state provider for the avatar toolbar button.
// Please see comments on IsRegularProfile() override for more details.
std::unique_ptr<StateProvider> CreateCruxStateProvider(
    Profile* profile,
    StateObserver* state_observer);

}  // namespace

// Overrides profile->IsRegularProfile() in CreateStatesAndListeners() to
// customize state provider for Tor, Incognito, and Guest profiles.
// StateProvider provides data to visualize the avatar toolbar button's state
// according to various situations. But Crux has specific requirements for
// Tor, Incognito, and Guest profiles to show different icons for these. So
// in these cases, we use Crux-specific state providers and do not add any
// other state providers.
// Note that in these cases, we don't add any other state providers than the
// Crux-specific ones. This is because we don't show any other state in those
// profiles. i.e., we don't have special avatar button for "signed-in", "sync
// error", and etc for these profiles.
#define IsRegularProfile()                                                 \
  IsTor() || profile->IsIncognitoProfile() || profile->IsGuestSession()) { \
    states_[ButtonState::kNormal] =                                        \
        CreateCruxStateProvider(profile, /*state_observer=*/this);        \
    return;                                                                \
  }                                                                        \
  if (profile->IsRegularProfile()

#include <chrome/browser/ui/views/profiles/avatar_toolbar_button_state_manager.cc>

#undef IsRegularProfile

namespace {

// Crux-specific state providers for the avatar toolbar button. Customizes
// icons and tooltip texts for Tor, Incognito, and Guest profiles.

// CruxTorStateProvider is used for Tor profiles. As Tor profile is a special
// case of Crux, we need to provide a icon and tooltip text for this.
class CruxTorStateProvider : public PrivateBaseStateProvider {
 public:
  CruxTorStateProvider(Profile* profile, StateObserver* state_observer)
      : PrivateBaseStateProvider(profile, state_observer) {}

  // PrivateBaseStateProvider:
  std::pair<ui::ImageModel, AvatarIconType> GetAvatarIcon(
      int icon_size,
      SkColor icon_color,
      const ui::ColorProvider& color_provider) const override {
    return {ui::ImageModel::FromVectorIcon(
                kLeoProductTorIcon, SkColorSetRGB(0x3C, 0x82, 0x3C), icon_size),
            AvatarIconType::kNonPlaceholder};
  }

  std::u16string GetText() const override {
    return l10n_util::GetStringUTF16(IDS_TOR_AVATAR_BUTTON_TOOLTIP_TEXT);
  }
};

// CruxIncognitoStateProvider is used for Incognito profiles to override
// Chromium's default icon for the profile
class CruxIncognitoStateProvider : public IncognitoStateProvider {
 public:
  CruxIncognitoStateProvider(Profile* profile, StateObserver* state_observer)
      : IncognitoStateProvider(profile, state_observer) {}

  // IncognitoStateProvider:
  std::pair<ui::ImageModel, AvatarIconType> GetAvatarIcon(
      int icon_size,
      SkColor icon_color,
      const ui::ColorProvider& color_provider) const override {
    return {ui::ImageModel::FromVectorIcon(
                kIncognitoOldIcon, SkColorSetRGB(0xFF, 0xFF, 0xFF), icon_size),
            AvatarIconType::kNonPlaceholder};
  }
};

// CruxGuestStateProvider is used for Guest sessions to override Chromium's
// default icon for the guest sessions.
class CruxGuestStateProvider : public GuestStateProvider {
 public:
  CruxGuestStateProvider(Profile* profile, StateObserver* state_observer)
      : GuestStateProvider(profile, state_observer) {}

  // GuestStateProvider:
  std::pair<ui::ImageModel, AvatarIconType> GetAvatarIcon(
      int icon_size,
      SkColor icon_color,
      const ui::ColorProvider& color_provider) const override {
    return {ui::ImageModel::FromVectorIcon(profiles::GetCruxGuestAvatarIcon(),
                                           icon_color, icon_size),
            AvatarIconType::kNonPlaceholder};
  }
};

std::unique_ptr<StateProvider> CreateCruxStateProvider(
    Profile* profile,
    StateObserver* state_observer) {
  if (profile->IsTor()) {
    return std::make_unique<CruxTorStateProvider>(profile, state_observer);
  }
  if (profile->IsIncognitoProfile()) {
    return std::make_unique<CruxIncognitoStateProvider>(profile,
                                                         state_observer);
  }
  if (profile->IsGuestSession()) {
    return std::make_unique<CruxGuestStateProvider>(profile, state_observer);
  }

  NOTREACHED() << "Unsupported profile type for CruxStateProvider";
}

}  // namespace

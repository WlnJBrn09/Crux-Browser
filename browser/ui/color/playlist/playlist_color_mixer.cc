/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/color/playlist/playlist_color_mixer.h"

#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "ui/color/color_mixer.h"
#include "ui/color/color_provider.h"
#include "ui/color/color_recipe.h"

namespace playlist {

void AddThemeColorMixer(ui::ColorProvider* provider,
                        const ui::ColorProviderKey& key) {
  ui::ColorMixer& mixer = provider->AddMixer();
  mixer[kColorCruxPlaylistAddedIcon] = {nala::kColorSystemfeedbackSuccessIcon};
  mixer[kColorCruxPlaylistCheckedIcon] = {nala::kColorIconInteractive};
  mixer[kColorCruxPlaylistSelectedBackground] = {
      nala::kColorContainerInteractive};
  mixer[kColorCruxPlaylistListBorder] = {nala::kColorDividerSubtle};
  mixer[kColorCruxPlaylistMoveDialogDescription] = {nala::kColorTextSecondary};
  mixer[kColorCruxPlaylistMoveDialogCreatePlaylistAndMoveTitle] = {
      nala::kColorTextPrimary};
  mixer[kColorCruxPlaylistNewPlaylistDialogNameLabel] = {
      nala::kColorTextPrimary};
  mixer[kColorCruxPlaylistNewPlaylistDialogItemsLabel] = {
      nala::kColorTextSecondary};
  mixer[kColorCruxPlaylistTextInteractive] = {nala::kColorTextInteractive};
}

}  // namespace playlist

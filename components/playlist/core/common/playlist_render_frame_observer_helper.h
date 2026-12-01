/* Copyright (c) 2024 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_COMPONENTS_PLAYLIST_CORE_COMMON_PLAYLIST_RENDER_FRAME_OBSERVER_HELPER_H_
#define CRUX_COMPONENTS_PLAYLIST_CORE_COMMON_PLAYLIST_RENDER_FRAME_OBSERVER_HELPER_H_

#include <vector>

#include "base/values.h"
#include "crux/components/playlist/core/common/mojom/playlist.mojom.h"

class GURL;

namespace playlist {

std::vector<mojom::PlaylistItemPtr> ExtractPlaylistItems(const GURL& url,
                                                         base::ListValue list);

}  // namespace playlist

#endif  // CRUX_COMPONENTS_PLAYLIST_CORE_COMMON_PLAYLIST_RENDER_FRAME_OBSERVER_HELPER_H_

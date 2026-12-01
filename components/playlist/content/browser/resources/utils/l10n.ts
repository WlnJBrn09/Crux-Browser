// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import { getLocale } from '$web-common/locale'

export type Message =
  | 'cruxDefaultPlaylistName'
  | 'cruxPlaylistContextMenuEdit'
  | 'cruxPlaylistContextMenuShare'
  | 'cruxPlaylistContextMenuKeepForOfflinePlaying'
  | 'cruxPlaylistContextMenuRemovePlayedContents'
  | 'cruxPlaylistContextMenuMove'
  | 'cruxPlaylistContextMenuRemoveOfflineData'
  | 'cruxPlaylistContextMenuRemoveFromPlaylist'
  | 'cruxPlaylistContextMenuRenamePlaylist'
  | 'cruxPlaylistContextMenuDeletePlaylist'
  | 'cruxPlaylistContextMenuViewOriginalPage'
  | 'cruxPlaylistEmptyFolderMessage'
  | 'cruxPlaylistTooltipCreatePlaylistFolder'
  | 'cruxPlaylistTooltipOpenPlaylistSettings'
  | 'cruxPlaylistTooltipClosePanel'
  | 'cruxPlaylistTooltipPlay'
  | 'cruxPlaylistTooltipPause'
  | 'cruxPlaylistTooltipNext'
  | 'cruxPlaylistTooltipPrevious'
  | 'cruxPlaylistTooltipToggleMuted'
  | 'cruxPlaylistTooltipShuffle'
  | 'cruxPlaylistTooltipRewind'
  | 'cruxPlaylistTooltipForward'
  | 'cruxPlaylistTooltipClose'
  | 'cruxPlaylistTooltipLoopOff'
  | 'cruxPlaylistTooltipLoopOne'
  | 'cruxPlaylistTooltipLoopAll'
  | 'cruxPlaylistFailedToPlayTitle'
  | 'cruxPlaylistFailedToPlayDescription'
  | 'cruxPlaylistFailedToPlayRecover'
  | 'cruxPlaylistAlertDismiss'
  | 'cruxPlaylistAddMediaFromPage'

export function getLocalizedString(message: Message) {
  return getLocale(message)
}

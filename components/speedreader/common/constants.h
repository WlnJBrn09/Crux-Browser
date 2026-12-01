// Copyright (c) 2022 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef CRUX_COMPONENTS_SPEEDREADER_COMMON_CONSTANTS_H_
#define CRUX_COMPONENTS_SPEEDREADER_COMMON_CONSTANTS_H_

#include "components/grit/crux_components_strings.h"
#include "ui/base/webui/web_ui_util.h"

namespace speedreader {

inline constexpr webui::LocalizedString kLocalizedStrings[] = {
    {"cruxReaderModeCaption", IDS_READER_MODE_CAPTION},
    {"cruxReaderModeClose", IDS_READER_MODE_CLOSE},
    {"cruxReaderModeExit", IDS_READER_MODE_EXIT},
    {"cruxReaderModeVoice", IDS_READER_MODE_VOICE},
    {"cruxReaderModeTune", IDS_READER_MODE_TUNE},
    {"cruxReaderModeAppearance", IDS_READER_MODE_APPEARANCE},
    {"cruxReaderModeAppearanceThemeLight",
     IDS_READER_MODE_APPEARANCE_THEME_LIGHT},
    {"cruxReaderModeAppearanceThemeSepia",
     IDS_READER_MODE_APPEARANCE_THEME_SEPIA},
    {"cruxReaderModeAppearanceThemeDark",
     IDS_READER_MODE_APPEARANCE_THEME_DARK},
    {"cruxReaderModeAppearanceThemeSystem",
     IDS_READER_MODE_APPEARANCE_THEME_SYSTEM},
    {"cruxReaderModeAppearanceFontSans", IDS_READER_MODE_APPEARANCE_FONT_SANS},
    {"cruxReaderModeAppearanceFontSerif",
     IDS_READER_MODE_APPEARANCE_FONT_SERIF},
    {"cruxReaderModeAppearanceFontMono", IDS_READER_MODE_APPEARANCE_FONT_MONO},
    {"cruxReaderModeAppearanceFontDyslexic",
     IDS_READER_MODE_APPEARANCE_FONT_DYSLEXIC},
    {"cruxReaderModeAppearanceColumnWidthNarrow",
     IDS_READER_MODE_APPEARANCE_COLUMN_WIDTH_NARROW},
    {"cruxReaderModeAppearanceColumnWidthWide",
     IDS_READER_MODE_APPEARANCE_COLUMN_WIDTH_WIDE},
    {"cruxReaderModeTextToSpeech", IDS_READER_MODE_TEXT_TO_SPEECH},
    {"cruxReaderModeAI", IDS_READER_MODE_AI},
    {"cruxReaderModeFontSizeDecrease",
     IDS_READER_MODE_APPEARANCE_FONT_SIZE_DECREASE},
    {"cruxReaderModeFontSizeIncrease",
     IDS_READER_MODE_APPEARANCE_FONT_SIZE_INCREASE},
    {"cruxReaderModeTtsRewind", IDS_READER_MODE_TEXT_TO_SPEECH_REWIND},
    {"cruxReaderModeTtsPlayPause", IDS_READER_MODE_TEXT_TO_SPEECH_PLAY_PAUSE},
    {"cruxReaderModeTtsForward", IDS_READER_MODE_TEXT_TO_SPEECH_FORWARD},
    {"cruxReaderModeTtsSpeedDecrease",
     IDS_READER_MODE_TEXT_TO_SPEECH_SPEED_DECREASE},
    {"cruxReaderModeTtsSpeedIncrease",
     IDS_READER_MODE_TEXT_TO_SPEECH_SPEED_INCREASE},
};

}  // namespace speedreader

#endif  // CRUX_COMPONENTS_SPEEDREADER_COMMON_CONSTANTS_H_

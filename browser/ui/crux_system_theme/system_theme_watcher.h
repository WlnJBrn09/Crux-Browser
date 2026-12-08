/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_CRUX_SYSTEM_THEME_SYSTEM_THEME_WATCHER_H_
#define CRUX_BROWSER_UI_CRUX_SYSTEM_THEME_SYSTEM_THEME_WATCHER_H_

#include <optional>

#include "base/memory/weak_ptr.h"
#include "base/threading/sequence_bound.h"
#include "crux/ui/color/crux_system_palette.h"

namespace crux {

// Reads the desktop palette before the first window is painted. Blocking, so
// call it early in startup.
void LoadSystemPaletteAtStartup();

// Repaints the UI when the desktop palette changes (e.g. `omarchy-theme-set`).
class SystemThemeWatcher {
 public:
  SystemThemeWatcher();
  SystemThemeWatcher(const SystemThemeWatcher&) = delete;
  SystemThemeWatcher& operator=(const SystemThemeWatcher&) = delete;
  ~SystemThemeWatcher();

 private:
  class FileWatcher;

  void OnPaletteLoaded(std::optional<SystemPalette> palette);

  base::SequenceBound<FileWatcher> file_watcher_;
  base::WeakPtrFactory<SystemThemeWatcher> weak_factory_{this};
};

}  // namespace crux

#endif  // CRUX_BROWSER_UI_CRUX_SYSTEM_THEME_SYSTEM_THEME_WATCHER_H_

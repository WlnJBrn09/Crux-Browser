/* Copyright (c) 2026 The Crux Browser Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/crux_system_theme/system_theme_watcher.h"

#include <memory>
#include <utility>
#include <vector>

#include "base/files/file_path_watcher.h"
#include "base/functional/bind.h"
#include "base/task/bind_post_task.h"
#include "base/task/thread_pool.h"
#include "base/timer/timer.h"
#include "ui/native_theme/native_theme.h"

namespace crux {

namespace {

// Theme switchers write several files in a row; reload once they settle.
constexpr base::TimeDelta kSettleDelay = base::Milliseconds(250);

}  // namespace

void LoadSystemPaletteAtStartup() {
  SetSystemPalette(LoadSystemPalette());
}

// Lives on a blocking sequence: watches the palette directories and reports
// the reloaded palette.
class SystemThemeWatcher::FileWatcher {
 public:
  using Callback = base::RepeatingCallback<void(std::optional<SystemPalette>)>;

  explicit FileWatcher(Callback on_loaded) : on_loaded_(std::move(on_loaded)) {
    for (const base::FilePath& dir : GetSystemPaletteWatchDirs()) {
      auto watcher = std::make_unique<base::FilePathWatcher>();
      // The path need not exist yet; Linux watches the nearest ancestor.
      if (watcher->Watch(dir, base::FilePathWatcher::Type::kNonRecursive,
                         base::BindRepeating(&FileWatcher::OnChanged,
                                             base::Unretained(this)))) {
        watchers_.push_back(std::move(watcher));
      }
    }
  }

 private:
  void OnChanged(const base::FilePath&, bool error) {
    settle_.Start(FROM_HERE, kSettleDelay,
                  base::BindOnce(&FileWatcher::Reload, base::Unretained(this)));
  }

  void Reload() { on_loaded_.Run(LoadSystemPalette()); }

  Callback on_loaded_;
  std::vector<std::unique_ptr<base::FilePathWatcher>> watchers_;
  base::OneShotTimer settle_;
};

SystemThemeWatcher::SystemThemeWatcher() {
  file_watcher_.emplace(
      base::ThreadPool::CreateSequencedTaskRunner(
          {base::MayBlock(), base::TaskPriority::USER_VISIBLE}),
      base::BindPostTaskToCurrentDefault(
          base::BindRepeating(&SystemThemeWatcher::OnPaletteLoaded,
                              weak_factory_.GetWeakPtr())));
}

SystemThemeWatcher::~SystemThemeWatcher() = default;

void SystemThemeWatcher::OnPaletteLoaded(std::optional<SystemPalette> palette) {
  if (!SetSystemPalette(std::move(palette))) {
    return;
  }
  // Fresh color providers for the UI; windows and web contents re-read the
  // light/dark mode (CruxThemeService) as they repaint.
  ui::NativeTheme::GetInstanceForNativeUi()->NotifyOnNativeThemeUpdated();
  ui::NativeTheme::GetInstanceForWeb()->NotifyOnNativeThemeUpdated();
}

}  // namespace crux

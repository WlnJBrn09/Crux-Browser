/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_SHIELDS_UI_CONTENTS_CACHE_H_
#define CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_SHIELDS_UI_CONTENTS_CACHE_H_

#include <memory>

#include "base/memory/raw_ptr.h"
#include "base/timer/timer.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

class BrowserWindowInterface;
class WebUIContentsWrapper;

// Manages caching of Crux Shields WebUI contents to improve performance when
// repeatedly opening the Shields panel within the Page Info bubble.
class CruxShieldsUIContentsCache {
 public:
  DECLARE_USER_DATA(CruxShieldsUIContentsCache);

  // `host` is the UnownedUserDataHost of the browser window this cache
  // belongs to.
  explicit CruxShieldsUIContentsCache(ui::UnownedUserDataHost& host);

  CruxShieldsUIContentsCache(const CruxShieldsUIContentsCache&) = delete;
  CruxShieldsUIContentsCache& operator=(const CruxShieldsUIContentsCache&) =
      delete;

  ~CruxShieldsUIContentsCache();

  // Returns the instance owned by `browser`, or nullptr.
  static CruxShieldsUIContentsCache* From(BrowserWindowInterface* browser);

  // Retrieves and releases ownership of the cached Shields WebUI contents.
  // Returns nullptr if no cached contents are available.
  std::unique_ptr<WebUIContentsWrapper> GetCachedShieldsUIContents();

  // Stores the Shields WebUI contents in the cache and starts the expiry timer.
  // If there is a currently cached WebContents, it will be released.
  void CacheShieldsUIContents(
      std::unique_ptr<WebUIContentsWrapper> contents_wrapper);

  // Clears the cached Shields WebUI contents.
  void ResetCachedShieldsUIContents();

 private:
  std::unique_ptr<WebUIContentsWrapper> contents_wrapper_;
  std::unique_ptr<base::RetainingOneShotTimer> cache_timer_;
  ui::ScopedUnownedUserData<CruxShieldsUIContentsCache>
      scoped_unowned_user_data_;
};

#endif  // CRUX_BROWSER_UI_VIEWS_PAGE_INFO_CRUX_SHIELDS_UI_CONTENTS_CACHE_H_

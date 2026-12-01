/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/page_info/crux_shields_ui_contents_cache.h"

#include "base/check.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/webui/top_chrome/webui_contents_wrapper.h"

namespace {

// Duration after which the cached Shields WebUI contents wrapper expires.
constexpr auto kCacheExpiryInterval = base::Seconds(30);

}  // namespace

DEFINE_USER_DATA(CruxShieldsUIContentsCache);

CruxShieldsUIContentsCache::CruxShieldsUIContentsCache(
    ui::UnownedUserDataHost& host)
    : cache_timer_(std::make_unique<base::RetainingOneShotTimer>(
          FROM_HERE,
          kCacheExpiryInterval,
          base::BindRepeating(
              &CruxShieldsUIContentsCache::ResetCachedShieldsUIContents,
              base::Unretained(this)))),
      scoped_unowned_user_data_(host, *this) {}

CruxShieldsUIContentsCache::~CruxShieldsUIContentsCache() = default;

// static
CruxShieldsUIContentsCache* CruxShieldsUIContentsCache::From(
    BrowserWindowInterface* browser) {
  return Get(browser->GetUnownedUserDataHost());
}

std::unique_ptr<WebUIContentsWrapper>
CruxShieldsUIContentsCache::GetCachedShieldsUIContents() {
  cache_timer_->Stop();
  return std::move(contents_wrapper_);
}

void CruxShieldsUIContentsCache::CacheShieldsUIContents(
    std::unique_ptr<WebUIContentsWrapper> contents_wrapper) {
  contents_wrapper_ = std::move(contents_wrapper);
  if (contents_wrapper_) {
    cache_timer_->Reset();
  }
}

void CruxShieldsUIContentsCache::ResetCachedShieldsUIContents() {
  CacheShieldsUIContents(nullptr);
}

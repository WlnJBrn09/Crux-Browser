/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "third_party/blink/renderer/core/dom/document.h"

#include "crux/components/crux_page_graph/common/buildflags.h"
#include "third_party/blink/renderer/platform/weborigin/kurl.h"

namespace {

// Convert crux to chrome as early as possible for renderer side url checks
blink::KURL RewriteCruxToChrome(const blink::KURL& crux_url) {
  if (!crux_url.ProtocolIs("crux")) {
    return crux_url;
  }
  blink::KURL chrome_url(crux_url);
  chrome_url.SetProtocol("chrome");
  return chrome_url;
}

}  // namespace

#define ProcessJavaScriptUrl ProcessJavaScriptUrl_ChromiumImpl
#include <third_party/blink/renderer/core/dom/document.cc>
#undef ProcessJavaScriptUrl

namespace blink {

void Document::ProcessJavaScriptUrl(const KURL& url,
                                    const DOMWrapperWorld* world) {
#if BUILDFLAG(ENABLE_CRUX_PAGE_GRAPH)
  probe::RegisterPageGraphJavaScriptUrl(this, url);
#endif
  ProcessJavaScriptUrl_ChromiumImpl(url, world);
}

}  // namespace blink

/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "content/public/browser/browser_url_handler.h"
#include "content/public/common/url_constants.h"
#include "url/gurl.h"

namespace {

GURL* RewriteExpectedURLCruxToChrome(GURL* url) {
  if (url && url->SchemeIs(content::kCruxUIScheme)) {
    GURL::Replacements replacements;
    replacements.SetSchemeStr(content::kChromeUIScheme);
    *url = url->ReplaceComponents(replacements);
  }
  return url;
}

}  // namespace

// crux:// is a display-only scheme that maps to chrome:// internally.
// When tests navigate to crux:// URLs using
// NavigateToURLBlockUntilNavigationsComplete or similar, the actual committed
// URL will chrome://. We need to fix up the expected URL before comparing so
// that navigation observers correctly match crux:// URLs with their chrome://
// equivalents.
#define RewriteURLIfNecessary(URL, BROWSER_CONTEXT) \
  RewriteURLIfNecessary(RewriteExpectedURLCruxToChrome(URL), BROWSER_CONTEXT)

#include <content/public/test/test_navigation_observer.cc>

#undef RewriteURLIfNecessary

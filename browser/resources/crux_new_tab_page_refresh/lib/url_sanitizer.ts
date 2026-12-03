/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// URLs used for navigation (link hrefs, window.open). Advertiser- or
// server-controlled values flow here (e.g. rich-media destinationUrl), so
// only https is navigable: no http downgrade, and internal `chrome:` URLs
// must never be reached through this path.
const allowedNavigationProtocols = new Set(['https:'])

// Sponsored tile images are served by the browser process from this
// single internal host; it is the only `chrome:` URL an <img> may load.
const allowedImageHosts = new Set(['branded-wallpaper'])

function parseURL(urlString: string): URL | null {
  try {
    return new URL(urlString)
  } catch {
    return null
  }
}

export function sanitizeExternalURL(urlString: string) {
  const url = parseURL(urlString)
  if (!url || !allowedNavigationProtocols.has(url.protocol)) {
    return ''
  }
  return url.toString()
}

export function sanitizeImageURL(urlString: string) {
  const url = parseURL(urlString)
  if (!url) {
    return ''
  }
  if (url.protocol === 'https:') {
    return url.toString()
  }
  if (url.protocol === 'chrome:' && allowedImageHosts.has(url.hostname)) {
    return url.toString()
  }
  return ''
}
